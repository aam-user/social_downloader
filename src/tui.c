#define _POSIX_C_SOURCE 200809L
#include "tui.h"

#include <errno.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

/* ANSI sequences */
#define SEQ_ALT_SCREEN_ON   "\033[?1049h"
#define SEQ_ALT_SCREEN_OFF  "\033[?1049l"
#define SEQ_MOUSE_ON        "\033[?1000h\033[?1006h"
#define SEQ_MOUSE_OFF       "\033[?1006l\033[?1000l"
#define SEQ_SYNC_BEGIN      "\033[?2026h"
#define SEQ_SYNC_END        "\033[?2026l"
#define SEQ_CURSOR_HIDE     "\033[?25l"
#define SEQ_CURSOR_SHOW     "\033[?25h"
#define SEQ_HOME            "\033[H"
#define SEQ_CLEAR_ALL       "\033[2J"
#define SEQ_ERASE_EOL       "\033[K"
#define SEQ_ERASE_EOS       "\033[J"
#define SEQ_RESET           "\033[0m"

/* Color palette */
#define COL_BOLD_CYAN   "\033[1;36m"
#define COL_CYAN        "\033[36m"
#define COL_BOLD_WHITE  "\033[1;37m"
#define COL_DIM         "\033[2;37m"
#define COL_BOLD_GREEN  "\033[1;32m"
#define COL_BOLD_RED    "\033[1;31m"
#define COL_BOLD_YELLOW "\033[1;33m"
#define COL_SEL_BG      "\033[48;5;24m\033[1;37m"
#define COL_HEADER_BG   "\033[48;5;235m"
#define COL_PROMPT_BG   "\033[48;5;236m"

static struct termios g_orig_termios;
static int g_tui_active = 0;
static volatile sig_atomic_t g_resized = 0;
static volatile sig_atomic_t g_interrupted = 0;
static int g_rows = 24;
static int g_cols = 80;
static int g_last_menu_start_row = 4;
static int g_last_prompt_row = 10;

/* Preserved session history printed to standard terminal on exit */
static char g_history[TUI_MAX_LOG_LINES][TUI_MAX_LINE_LEN];
static int g_history_count = 0;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} FrameBuffer;

static void write_all(int fd, const char *buf, size_t len) {
    size_t off = 0;
    while (off < len) {
        ssize_t n = write(fd, buf + off, len - off);
        if (n < 0) {
            if (errno == EINTR) continue;
            break;
        }
        off += (size_t)n;
    }
}

static void fb_init(FrameBuffer *fb) {
    fb->cap = 16384;
    fb->len = 0;
    fb->data = (char *)malloc(fb->cap);
}

static void fb_free(FrameBuffer *fb) {
    free(fb->data);
    fb->data = NULL;
    fb->len = 0;
    fb->cap = 0;
}

static void fb_ensure(FrameBuffer *fb, size_t extra) {
    if (!fb->data) return;
    if (fb->len + extra + 1 <= fb->cap) return;
    size_t new_cap = fb->cap * 2;
    while (new_cap < fb->len + extra + 1) new_cap *= 2;
    char *p = (char *)realloc(fb->data, new_cap);
    if (p) {
        fb->data = p;
        fb->cap = new_cap;
    }
}

static void fb_append_n(FrameBuffer *fb, const char *s, size_t n) {
    if (!s || n == 0) return;
    fb_ensure(fb, n);
    if (fb->len + n + 1 <= fb->cap) {
        memcpy(fb->data + fb->len, s, n);
        fb->len += n;
        fb->data[fb->len] = '\0';
    }
}

static void fb_append(FrameBuffer *fb, const char *s) {
    if (s) fb_append_n(fb, s, strlen(s));
}

static void fb_appendf(FrameBuffer *fb, const char *fmt, ...) {
    char tmp[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(tmp, sizeof(tmp), fmt, ap);
    va_end(ap);
    if (n > 0) {
        size_t len = (size_t)n < sizeof(tmp) ? (size_t)n : sizeof(tmp) - 1;
        fb_append_n(fb, tmp, len);
    }
}

static void fb_append_clipped(FrameBuffer *fb, const char *s, int max_cols) {
    if (!s || max_cols <= 0) return;
    int len = (int)strlen(s);
    if (len <= max_cols) {
        fb_append_n(fb, s, (size_t)len);
    } else if (max_cols > 3) {
        fb_append_n(fb, s, (size_t)(max_cols - 3));
        fb_append(fb, "...");
    } else {
        fb_append_n(fb, s, (size_t)max_cols);
    }
}

static void fb_append_repeat(FrameBuffer *fb, const char *ch, int count) {
    for (int i = 0; i < count; i++) {
        fb_append(fb, ch);
    }
}

static void handle_sigwinch(int sig) {
    (void)sig;
    g_resized = 1;
}

static void handle_sigterm(int sig) {
    (void)sig;
    g_interrupted = 1;
}

static void update_terminal_size(void) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0 && ws.ws_col > 0) {
        g_rows = ws.ws_row < 12 ? 12 : ws.ws_row;
        g_cols = ws.ws_col < 40 ? 40 : ws.ws_col;
    }
    g_resized = 0;
}

int tui_init(void) {
    if (g_tui_active) return 0;

    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) {
        return -1;
    }

    if (tcgetattr(STDIN_FILENO, &g_orig_termios) == -1) {
        return -1;
    }

    struct termios raw = g_orig_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        return -1;
    }

    struct sigaction sa_winch;
    memset(&sa_winch, 0, sizeof(sa_winch));
    sa_winch.sa_handler = handle_sigwinch;
    sigaction(SIGWINCH, &sa_winch, NULL);

    struct sigaction sa_term;
    memset(&sa_term, 0, sizeof(sa_term));
    sa_term.sa_handler = handle_sigterm;
    sigaction(SIGINT, &sa_term, NULL);
    sigaction(SIGTERM, &sa_term, NULL);

    atexit(tui_shutdown);

    g_tui_active = 1;
    update_terminal_size();

    const char *init_seq = SEQ_ALT_SCREEN_ON SEQ_MOUSE_ON SEQ_CURSOR_HIDE SEQ_HOME SEQ_CLEAR_ALL;
    write_all(STDOUT_FILENO, init_seq, strlen(init_seq));
    return 0;
}

void tui_shutdown(void) {
    if (!g_tui_active) return;
    g_tui_active = 0;

    const char *exit_seq = SEQ_MOUSE_OFF SEQ_CURSOR_SHOW SEQ_RESET SEQ_ALT_SCREEN_OFF;
    write_all(STDIN_FILENO, "", 0);
    write_all(STDOUT_FILENO, exit_seq, strlen(exit_seq));
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_orig_termios);

    /* Print preserved session history into standard terminal buffer */
    if (g_history_count > 0) {
        printf("\n=== Social Media Downloader - Session History ===\n");
        for (int i = 0; i < g_history_count; i++) {
            printf("%s\n", g_history[i]);
        }
        printf("=================================================\n\n");
        fflush(stdout);
    }
}

void tui_get_size(int *rows, int *cols) {
    if (g_resized) update_terminal_size();
    if (rows) *rows = g_rows;
    if (cols) *cols = g_cols;
}

void tui_history_add(const char *fmt, ...) {
    if (g_history_count >= TUI_MAX_LOG_LINES) {
        memmove(&g_history[0], &g_history[1], sizeof(g_history[0]) * (TUI_MAX_LOG_LINES - 1));
        g_history_count = TUI_MAX_LOG_LINES - 1;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(g_history[g_history_count], TUI_MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    g_history_count++;
}

int tui_history_count(void) {
    return g_history_count;
}

const char *tui_history_get(int index) {
    if (index < 0 || index >= g_history_count) return "";
    return g_history[index];
}

void tui_log_init(TuiLog *log) {
    if (!log) return;
    log->count = 0;
    log->scroll_offset = 0;
}

void tui_log_clear(TuiLog *log) {
    if (!log) return;
    log->count = 0;
    log->scroll_offset = 0;
}

void tui_log_add(TuiLog *log, const char *fmt, ...) {
    if (!log) return;
    if (log->count >= TUI_MAX_LOG_LINES) {
        memmove(&log->lines[0], &log->lines[1], sizeof(log->lines[0]) * (TUI_MAX_LOG_LINES - 1));
        log->count = TUI_MAX_LOG_LINES - 1;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(log->lines[log->count], TUI_MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    log->count++;
    log->scroll_offset = 0;
}

void tui_log_update_last(TuiLog *log, const char *fmt, ...) {
    if (!log) return;
    if (log->count == 0) {
        log->count = 1;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(log->lines[log->count - 1], TUI_MAX_LINE_LEN, fmt, ap);
    va_end(ap);
}

void tui_log_scroll(TuiLog *log, int delta, int viewport_rows) {
    if (!log || viewport_rows <= 0) return;
    int max_scroll = log->count - viewport_rows;
    if (max_scroll < 0) max_scroll = 0;
    log->scroll_offset += delta;
    if (log->scroll_offset < 0) log->scroll_offset = 0;
    if (log->scroll_offset > max_scroll) log->scroll_offset = max_scroll;
}

static int prompt_prefix_len(const TuiView *view) {
    const char *lbl = (view && view->prompt_label) ? view->prompt_label : "Input";
    /* Format: "  > <label>: " */
    return 4 + (int)strlen(lbl) + 2;
}

void tui_render(const TuiView *view) {
    if (!g_tui_active || !view) return;
    if (g_resized) update_terminal_size();

    int rows = g_rows;
    int cols = g_cols;
    int ui_w = cols;

    FrameBuffer fb;
    fb_init(&fb);
    fb_append(&fb, SEQ_SYNC_BEGIN SEQ_CURSOR_HIDE SEQ_HOME);

    /* === 1. COMPACT STICKY HEADER (Rows 1..2, full terminal width) === */
    const char *title = view->title ? view->title : "SOCIAL MEDIA DOWNLOADER";
    const char *context = view->context ? view->context : "";

    fb_appendf(&fb, "\033[1;1H%s%s  * %s", COL_HEADER_BG, COL_BOLD_CYAN, title);
    int used = 4 + (int)strlen(title);
    if (context[0] != '\0' && ui_w > used + 8) {
        fb_appendf(&fb, "  %s|  %s", COL_DIM, COL_BOLD_WHITE);
        used += 5;
        int avail = ui_w - used - 2;
        if (avail > 0) {
            int clen = (int)strlen(context);
            fb_append_clipped(&fb, context, avail);
            used += clen > avail ? avail : clen;
        }
    }
    if (ui_w > used) fb_append_repeat(&fb, " ", ui_w - used);
    fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);

    fb_appendf(&fb, "\033[2;1H%s", COL_CYAN);
    fb_append_repeat(&fb, "-", ui_w);
    fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);

    /* === 2. COMPACT BODY (Starts right at row 3, hugs content) === */
    int cur_row = 3;
    int has_toast = (view->toast && view->toast[0] != '\0');
    int footer_rows = has_toast ? 4 : 3; /* divider + prompt + status (+ optional toast) */
    int max_body_row = rows - footer_rows;

    if (view->section_title && view->section_title[0] != '\0' && cur_row <= max_body_row) {
        fb_appendf(&fb, "\033[%d;1H  %s", cur_row, COL_BOLD_YELLOW);
        fb_append_clipped(&fb, view->section_title, ui_w - 4);
        fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
        cur_row++;
    }

    /* Menu items */
    g_last_menu_start_row = cur_row;
    if (view->items && view->item_count > 0) {
        for (int i = 0; i < view->item_count && cur_row <= max_body_row; i++) {
            const TuiMenuItem *it = &view->items[i];
            int is_sel = (i == view->selected_idx);
            fb_appendf(&fb, "\033[%d;1H", cur_row);
            if (is_sel) {
                fb_appendf(&fb, "  %s > [%d] %-7s %s %s",
                           COL_SEL_BG, it->id, it->label, it->desc, SEQ_RESET);
            } else {
                fb_appendf(&fb, "    %s[%d]%s %-7s %s%s%s",
                           COL_BOLD_CYAN, it->id, SEQ_RESET,
                           it->label, COL_DIM, it->desc, SEQ_RESET);
            }
            fb_append(&fb, SEQ_ERASE_EOL);
            cur_row++;
        }
    }

    /* Compact log viewport: only as tall as needed, bounded by available space */
    int log_avail = max_body_row - cur_row + 1;
    if (view->log && view->log->count > 0 && log_avail > 1) {
        /* 1 thin separator line between menu and log if menu was shown */
        if (view->items && view->item_count > 0) {
            fb_appendf(&fb, "\033[%d;1H%s", cur_row, SEQ_ERASE_EOL);
            cur_row++;
            log_avail--;
        }
        int total = view->log->count;
        int show_count = total < log_avail ? total : log_avail;
        int end_idx = total - view->log->scroll_offset;
        if (end_idx < 0) end_idx = 0;
        int start_idx = end_idx - show_count;
        if (start_idx < 0) start_idx = 0;

        for (int i = start_idx; i < end_idx && cur_row <= max_body_row; i++) {
            const char *line = view->log->lines[i];
            const char *color = COL_DIM;
            if (strncmp(line, "[OK]", 4) == 0) color = COL_BOLD_GREEN;
            else if (strncmp(line, "[ERROR]", 7) == 0) color = COL_BOLD_RED;
            else if (strncmp(line, "[INFO]", 6) == 0) color = COL_CYAN;
            else if (strncmp(line, "[WARNING]", 9) == 0) color = COL_BOLD_YELLOW;
            else if (strncmp(line, "[FILES]", 7) == 0) color = COL_BOLD_WHITE;

            fb_appendf(&fb, "\033[%d;1H  %s", cur_row, color);
            fb_append_clipped(&fb, line, ui_w - 4);
            fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
            cur_row++;
        }
    }

    /* === 3. PROMPT & STATUS IMMEDIATELY BELOW CONTENT (Full width, no vertical gap) === */
    if (has_toast) {
        fb_appendf(&fb, "\033[%d;1H  %s", cur_row, view->toast_is_error ? COL_BOLD_RED : COL_BOLD_GREEN);
        fb_append_clipped(&fb, view->toast, ui_w - 4);
        fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
        cur_row++;
    }

    /* Divider */
    fb_appendf(&fb, "\033[%d;1H%s", cur_row, COL_CYAN);
    fb_append_repeat(&fb, "-", ui_w);
    fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
    cur_row++;

    /* Input Prompt */
    int r_prmpt = cur_row;
    g_last_prompt_row = r_prmpt;
    const char *lbl = view->prompt_label ? view->prompt_label : "Input";
    const char *inp = view->input_buf ? view->input_buf : "";
    int p_len = prompt_prefix_len(view);
    int max_inp_cols = ui_w - p_len - 2;
    if (max_inp_cols < 8) max_inp_cols = 8;

    int inp_len = (int)strlen(inp);
    int cpos = view->cursor_pos;
    if (cpos < 0) cpos = 0;
    if (cpos > inp_len) cpos = inp_len;

    int view_off = 0;
    if (cpos >= max_inp_cols) {
        view_off = cpos - max_inp_cols + 1;
    }

    fb_appendf(&fb, "\033[%d;1H%s  %s> %s: %s",
               r_prmpt, COL_PROMPT_BG, COL_BOLD_CYAN, lbl, COL_BOLD_WHITE);
    fb_append_clipped(&fb, inp + view_off, max_inp_cols);
    int shown_len = inp_len - view_off;
    if (shown_len > max_inp_cols) shown_len = max_inp_cols;
    int prmpt_pad = ui_w - p_len - shown_len;
    if (prmpt_pad > 0) fb_append_repeat(&fb, " ", prmpt_pad);
    fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
    cur_row++;

    /* Status Bar */
    const char *hint = view->status_hint ? view->status_hint : "Click options/prompt | Scroll log | Ctrl+C Exit";
    fb_appendf(&fb, "\033[%d;1H%s  ", cur_row, COL_DIM);
    fb_append_clipped(&fb, hint, ui_w - 4);
    fb_append(&fb, SEQ_RESET SEQ_ERASE_EOL);
    cur_row++;

    /* Erase anything below the compact UI */
    if (cur_row <= rows) {
        fb_appendf(&fb, "\033[%d;1H%s", cur_row, SEQ_ERASE_EOS);
    }

    /* Position cursor inside prompt if editing */
    if (view->show_cursor) {
        int cursor_col = p_len + (cpos - view_off) + 1;
        if (cursor_col > ui_w) cursor_col = ui_w;
        fb_appendf(&fb, "\033[%d;%dH%s", r_prmpt, cursor_col, SEQ_CURSOR_SHOW);
    }

    fb_append(&fb, SEQ_SYNC_END);
    write_all(STDOUT_FILENO, fb.data, fb.len);
    fb_free(&fb);
}

static int read_byte_timeout(int timeout_ms, unsigned char *out) {
    fd_set rfds;
    FD_ZERO(&rfds);
    FD_SET(STDIN_FILENO, &rfds);
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    int r = select(STDIN_FILENO + 1, &rfds, NULL, NULL, timeout_ms >= 0 ? &tv : NULL);
    if (r <= 0) return 0;
    ssize_t n = read(STDIN_FILENO, out, 1);
    return n == 1 ? 1 : 0;
}

TuiEvent tui_poll_event(int timeout_ms) {
    TuiEvent ev;
    memset(&ev, 0, sizeof(ev));

    if (g_interrupted) {
        g_interrupted = 0;
        ev.type = TUI_EVENT_CTRL_C;
        return ev;
    }

    if (g_resized) {
        update_terminal_size();
        ev.type = TUI_EVENT_RESIZE;
        return ev;
    }

    unsigned char ch = 0;
    if (!read_byte_timeout(timeout_ms, &ch)) {
        if (g_interrupted) {
            g_interrupted = 0;
            ev.type = TUI_EVENT_CTRL_C;
        } else if (g_resized) {
            update_terminal_size();
            ev.type = TUI_EVENT_RESIZE;
        }
        return ev;
    }

    if (ch == 3) { ev.type = TUI_EVENT_CTRL_C; return ev; }
    if (ch == 21) { ev.type = TUI_EVENT_CTRL_U; return ev; }
    if (ch == 11) { ev.type = TUI_EVENT_CTRL_K; return ev; }
    if (ch == '\r' || ch == '\n') { ev.type = TUI_EVENT_ENTER; return ev; }
    if (ch == 127 || ch == '\b') { ev.type = TUI_EVENT_BACKSPACE; return ev; }

    if (ch == '\033') {
        unsigned char seq[32];
        if (!read_byte_timeout(20, &seq[0])) {
            ev.type = TUI_EVENT_ESC;
            return ev;
        }
        if (seq[0] == '[') {
            if (!read_byte_timeout(20, &seq[1])) {
                ev.type = TUI_EVENT_ESC;
                return ev;
            }
            /* SGR Mouse: ESC [ < btn ; x ; y M/m */
            if (seq[1] == '<') {
                char buf[32];
                int idx = 0;
                unsigned char mch = 0;
                while (idx < 30 && read_byte_timeout(20, &mch)) {
                    if (mch == 'M' || mch == 'm') {
                        buf[idx] = '\0';
                        int btn = 0, mx = 0, my = 0;
                        if (sscanf(buf, "%d;%d;%d", &btn, &mx, &my) == 3) {
                            if (btn == 64) {
                                ev.type = TUI_EVENT_MOUSE_SCROLL_UP;
                            } else if (btn == 65) {
                                ev.type = TUI_EVENT_MOUSE_SCROLL_DOWN;
                            } else if (mch == 'M' && (btn & 3) == 0) {
                                ev.type = TUI_EVENT_MOUSE_CLICK;
                                ev.mouse_btn = btn;
                                ev.mouse_x = mx;
                                ev.mouse_y = my;
                            }
                        }
                        return ev;
                    }
                    buf[idx++] = (char)mch;
                }
                return ev;
            }

            if (seq[1] >= '0' && seq[1] <= '9') {
                unsigned char seq2 = 0;
                if (read_byte_timeout(20, &seq2) && seq2 == '~') {
                    if (seq[1] == '1' || seq[1] == '7') ev.type = TUI_EVENT_HOME;
                    else if (seq[1] == '3') ev.type = TUI_EVENT_DELETE;
                    else if (seq[1] == '4' || seq[1] == '8') ev.type = TUI_EVENT_END;
                    else if (seq[1] == '5') ev.type = TUI_EVENT_PAGE_UP;
                    else if (seq[1] == '6') ev.type = TUI_EVENT_PAGE_DOWN;
                }
                return ev;
            }

            switch (seq[1]) {
                case 'A': ev.type = TUI_EVENT_UP; break;
                case 'B': ev.type = TUI_EVENT_DOWN; break;
                case 'C': ev.type = TUI_EVENT_RIGHT; break;
                case 'D': ev.type = TUI_EVENT_LEFT; break;
                case 'H': ev.type = TUI_EVENT_HOME; break;
                case 'F': ev.type = TUI_EVENT_END; break;
                default: break;
            }
            return ev;
        } else if (seq[0] == 'O') {
            if (read_byte_timeout(20, &seq[1])) {
                if (seq[1] == 'H') ev.type = TUI_EVENT_HOME;
                else if (seq[1] == 'F') ev.type = TUI_EVENT_END;
            }
            return ev;
        }
        ev.type = TUI_EVENT_ESC;
        return ev;
    }

    if (ch >= 32 && ch < 127) {
        ev.type = TUI_EVENT_KEY_CHAR;
        ev.ch = (char)ch;
    }
    return ev;
}

int tui_hit_test_menu(const TuiView *view, int mouse_y) {
    if (!view || !view->items || view->item_count <= 0) return -1;
    int idx = mouse_y - g_last_menu_start_row;
    if (idx >= 0 && idx < view->item_count) {
        return idx;
    }
    return -1;
}

int tui_hit_test_prompt(const TuiView *view, int mouse_x, int mouse_y) {
    if (!view) return -1;
    if (mouse_y != g_last_prompt_row) return -1;
    int p_len = prompt_prefix_len(view);
    int rel = mouse_x - (p_len + 1);
    if (rel < 0) rel = 0;
    int inp_len = view->input_buf ? (int)strlen(view->input_buf) : 0;
    if (rel > inp_len) rel = inp_len;
    return rel;
}
