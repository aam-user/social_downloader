#define _POSIX_C_SOURCE 200809L
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "tui.h"

#ifdef _WIN32
    #include <direct.h>
    #include <windows.h>
    #define MKDIR(path) _mkdir(path)
    #define PATHSEP "\\"
#else
    #define MKDIR(path) mkdir(path, 0755)
    #define PATHSEP "/"
#endif

#define MAX_URL_LEN 512
#define MAX_PATH_LEN 256
#define DOWNLOADS_DIR "downloads"
#define BUFFER_SIZE 2048

typedef enum {
    PLATFORM_YOUTUBE = 0,
    PLATFORM_FACEBOOK = 1,
    PLATFORM_INSTAGRAM = 2,
    PLATFORM_TIKTOK = 3,
    PLATFORM_OTHER = 4
} Platform;

typedef enum {
    VIDEO = 1,
    AUDIO = 2,
    VIEW_LOG = 3,
    EXIT_APP = 4
} MainMenuChoice;

typedef enum {
    VIDEO_MP4 = 1,
    VIDEO_WEBM = 2,
    VIDEO_AVI = 3,
    VIDEO_MOV = 4,
    VIDEO_BACK = 5
} VideoFormatChoice;

typedef enum {
    AUDIO_MP3 = 1,
    AUDIO_M4A = 2,
    AUDIO_WAV = 3,
    AUDIO_OPUS = 4,
    AUDIO_FLAC = 5,
    AUDIO_BACK = 6
} AudioFormatChoice;

typedef enum {
    QUALITY_BEST = 1,
    QUALITY_HIGH = 2,
    QUALITY_MEDIUM = 3,
    QUALITY_LOW = 4,
    QUALITY_BACK = 5
} QualityChoice;

static TuiLog g_log;
static const char *APP_TITLE = "SOCIAL MEDIA DOWNLOADER v2.1";
static const char *APP_SUBTITLE = "YouTube | Facebook | Instagram | TikTok";

void create_downloads_directory(void) {
    MKDIR(DOWNLOADS_DIR);
}

int contains_ci(const char *haystack, const char *needle) {
    if (!haystack || !needle || !*needle) {
        return 0;
    }
    size_t needle_len = strlen(needle);
    for (const char *p = haystack; *p != '\0'; p++) {
        size_t i = 0;
        while (i < needle_len && p[i] != '\0' &&
               tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) {
            i++;
        }
        if (i == needle_len) {
            return 1;
        }
    }
    return 0;
}

Platform detect_platform(const char *url) {
    if (contains_ci(url, "youtube.com") || contains_ci(url, "youtu.be") ||
        contains_ci(url, "youtube-nocookie.com")) {
        return PLATFORM_YOUTUBE;
    }
    if (contains_ci(url, "facebook.com") || contains_ci(url, "fb.watch") ||
        contains_ci(url, "fb.com")) {
        return PLATFORM_FACEBOOK;
    }
    if (contains_ci(url, "instagram.com") || contains_ci(url, "instagr.am")) {
        return PLATFORM_INSTAGRAM;
    }
    if (contains_ci(url, "tiktok.com")) {
        return PLATFORM_TIKTOK;
    }
    return PLATFORM_OTHER;
}

const char *get_platform_name(Platform platform) {
    switch (platform) {
        case PLATFORM_YOUTUBE:   return "YouTube";
        case PLATFORM_FACEBOOK:  return "Facebook";
        case PLATFORM_INSTAGRAM: return "Instagram";
        case PLATFORM_TIKTOK:    return "TikTok";
        default:                 return "Other / Generic";
    }
}

const char *get_platform_folder(Platform platform) {
    switch (platform) {
        case PLATFORM_YOUTUBE:   return "youtube";
        case PLATFORM_FACEBOOK:  return "facebook";
        case PLATFORM_INSTAGRAM: return "instagram";
        case PLATFORM_TIKTOK:    return "tiktok";
        default:                 return "other";
    }
}

void build_platform_dir(Platform platform, char *out_dir, size_t out_size) {
    snprintf(out_dir, out_size, "%s%s%s", DOWNLOADS_DIR, PATHSEP, get_platform_folder(platform));
}

void create_platform_directory(Platform platform) {
    char target_dir[MAX_PATH_LEN];
    create_downloads_directory();
    build_platform_dir(platform, target_dir, sizeof(target_dir));
    MKDIR(target_dir);
}

const char *get_video_extension(VideoFormatChoice choice) {
    switch (choice) {
        case VIDEO_MP4:  return "mp4";
        case VIDEO_WEBM: return "webm";
        case VIDEO_AVI:  return "avi";
        case VIDEO_MOV:  return "mov";
        default:         return "mp4";
    }
}

const char *get_audio_extension(AudioFormatChoice choice) {
    switch (choice) {
        case AUDIO_MP3:  return "mp3";
        case AUDIO_M4A:  return "m4a";
        case AUDIO_WAV:  return "wav";
        case AUDIO_OPUS: return "opus";
        case AUDIO_FLAC: return "flac";
        default:         return "mp3";
    }
}

const char *get_quality_str(QualityChoice choice, int is_video) {
    if (is_video) {
        switch (choice) {
            case QUALITY_BEST:   return "bv*+ba/b";
            case QUALITY_HIGH:   return "bv*[height<=1080]+ba/b[height<=1080]/b";
            case QUALITY_MEDIUM: return "bv*[height<=720]+ba/b[height<=720]/b";
            case QUALITY_LOW:    return "bv*[height<=480]+ba/b[height<=480]/b";
            default:             return "bv*+ba/b";
        }
    } else {
        switch (choice) {
            case QUALITY_BEST:   return "320";
            case QUALITY_HIGH:   return "256";
            case QUALITY_MEDIUM: return "192";
            case QUALITY_LOW:    return "128";
            default:             return "192";
        }
    }
}

/* Interactive menu runner with mouse click, arrow keys, and anchored bottom prompt */
static int run_menu(const char *context, const char *section_title,
                    const TuiMenuItem *items, int item_count) {
    char input[32] = "";
    int cursor = 0;
    int selected = 0;
    char toast[128] = "";
    int toast_err = 0;

    while (1) {
        TuiView view = {
            .title = APP_TITLE,
            .subtitle = APP_SUBTITLE,
            .context = context,
            .section_title = section_title,
            .items = items,
            .item_count = item_count,
            .selected_idx = selected,
            .log = &g_log,
            .prompt_label = "Option",
            .input_buf = input,
            .cursor_pos = cursor,
            .show_cursor = 1,
            .status_hint = "Up/Down or Click option | Enter to confirm | Scroll wheel for log | Ctrl+C Exit",
            .toast = toast,
            .toast_is_error = toast_err
        };
        tui_render(&view);

        TuiEvent ev = tui_poll_event(100);
        if (ev.type == TUI_EVENT_NONE || ev.type == TUI_EVENT_RESIZE) {
            continue;
        }
        if (ev.type == TUI_EVENT_CTRL_C) {
            return -2; /* Global exit */
        }
        if (ev.type == TUI_EVENT_ESC) {
            return items[item_count - 1].id; /* Back / Exit */
        }
        if (ev.type == TUI_EVENT_UP) {
            selected = (selected - 1 + item_count) % item_count;
            toast[0] = '\0';
        } else if (ev.type == TUI_EVENT_DOWN) {
            selected = (selected + 1) % item_count;
            toast[0] = '\0';
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_UP) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, 3, rows - 10);
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_DOWN) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, -3, rows - 10);
        } else if (ev.type == TUI_EVENT_MOUSE_CLICK) {
            int hit = tui_hit_test_menu(&view, ev.mouse_y);
            if (hit >= 0) {
                return items[hit].id;
            }
            int p_pos = tui_hit_test_prompt(&view, ev.mouse_x, ev.mouse_y);
            if (p_pos >= 0) {
                cursor = p_pos;
            }
        } else if (ev.type == TUI_EVENT_LEFT && cursor > 0) {
            cursor--;
        } else if (ev.type == TUI_EVENT_RIGHT && cursor < (int)strlen(input)) {
            cursor++;
        } else if (ev.type == TUI_EVENT_HOME) {
            cursor = 0;
        } else if (ev.type == TUI_EVENT_END) {
            cursor = (int)strlen(input);
        } else if (ev.type == TUI_EVENT_CTRL_U) {
            input[0] = '\0';
            cursor = 0;
        } else if (ev.type == TUI_EVENT_BACKSPACE && cursor > 0) {
            int len = (int)strlen(input);
            memmove(&input[cursor - 1], &input[cursor], (size_t)(len - cursor + 1));
            cursor--;
        } else if (ev.type == TUI_EVENT_KEY_CHAR) {
            int len = (int)strlen(input);
            if (len < (int)sizeof(input) - 1) {
                memmove(&input[cursor + 1], &input[cursor], (size_t)(len - cursor + 1));
                input[cursor] = ev.ch;
                cursor++;
                toast[0] = '\0';
            }
        } else if (ev.type == TUI_EVENT_ENTER) {
            if (input[0] == '\0') {
                return items[selected].id;
            }
            int val = atoi(input);
            for (int i = 0; i < item_count; i++) {
                if (items[i].id == val) {
                    return val;
                }
            }
            snprintf(toast, sizeof(toast), "[ERROR] Invalid option '%s'. Choose 1-%d.", input, item_count);
            toast_err = 1;
            input[0] = '\0';
            cursor = 0;
        }
    }
}

/* Interactive anchored URL prompt with mouse click-to-position cursor */
static int prompt_url(const char *context, char *url_out, size_t max_len) {
    char buf[MAX_URL_LEN] = "";
    int cursor = 0;
    char toast[128] = "";

    while (1) {
        TuiView view = {
            .title = APP_TITLE,
            .subtitle = APP_SUBTITLE,
            .context = context,
            .section_title = "Paste or type the media URL below (click inside prompt to position cursor)",
            .items = NULL,
            .item_count = 0,
            .selected_idx = -1,
            .log = &g_log,
            .prompt_label = "URL",
            .input_buf = buf,
            .cursor_pos = cursor,
            .show_cursor = 1,
            .status_hint = "Enter to submit | Click in URL to move cursor | Ctrl+U clear | Esc back | Ctrl+C exit",
            .toast = toast,
            .toast_is_error = 1
        };
        tui_render(&view);

        TuiEvent ev = tui_poll_event(100);
        if (ev.type == TUI_EVENT_NONE || ev.type == TUI_EVENT_RESIZE) continue;
        if (ev.type == TUI_EVENT_CTRL_C) return -2;
        if (ev.type == TUI_EVENT_ESC) return -1;

        if (ev.type == TUI_EVENT_MOUSE_CLICK) {
            int p_pos = tui_hit_test_prompt(&view, ev.mouse_x, ev.mouse_y);
            if (p_pos >= 0) {
                cursor = p_pos;
            }
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_UP) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, 3, rows - 8);
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_DOWN) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, -3, rows - 8);
        } else if (ev.type == TUI_EVENT_LEFT && cursor > 0) {
            cursor--;
        } else if (ev.type == TUI_EVENT_RIGHT && cursor < (int)strlen(buf)) {
            cursor++;
        } else if (ev.type == TUI_EVENT_HOME) {
            cursor = 0;
        } else if (ev.type == TUI_EVENT_END) {
            cursor = (int)strlen(buf);
        } else if (ev.type == TUI_EVENT_CTRL_U) {
            buf[0] = '\0';
            cursor = 0;
        } else if (ev.type == TUI_EVENT_CTRL_K) {
            buf[cursor] = '\0';
        } else if (ev.type == TUI_EVENT_BACKSPACE && cursor > 0) {
            int len = (int)strlen(buf);
            memmove(&buf[cursor - 1], &buf[cursor], (size_t)(len - cursor + 1));
            cursor--;
        } else if (ev.type == TUI_EVENT_DELETE) {
            int len = (int)strlen(buf);
            if (cursor < len) {
                memmove(&buf[cursor], &buf[cursor + 1], (size_t)(len - cursor));
            }
        } else if (ev.type == TUI_EVENT_KEY_CHAR) {
            int len = (int)strlen(buf);
            if (len < (int)max_len - 1 && len < (int)sizeof(buf) - 1) {
                memmove(&buf[cursor + 1], &buf[cursor], (size_t)(len - cursor + 1));
                buf[cursor] = ev.ch;
                cursor++;
                toast[0] = '\0';
            }
        } else if (ev.type == TUI_EVENT_ENTER) {
            if (strlen(buf) == 0) {
                snprintf(toast, sizeof(toast), "[ERROR] URL cannot be empty.");
                continue;
            }
            snprintf(url_out, max_len, "%s", buf);
            return 0;
        }
    }
}

/* Runs a shell command and streams its output live into the scrollable TUI viewport */
static int run_streaming_command(const char *context, const char *command) {
    char full_cmd[BUFFER_SIZE + 16];
    snprintf(full_cmd, sizeof(full_cmd), "%s 2>&1", command);

    FILE *fp = popen(full_cmd, "r");
    if (!fp) {
        tui_log_add(&g_log, "[ERROR] Failed to launch command.");
        return -1;
    }

    int fd = fileno(fp);
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags != -1) {
        fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }

    char line_buf[TUI_MAX_LINE_LEN];
    int line_len = 0;
    int replace_last = 0;
    int eof_reached = 0;

    while (!eof_reached) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(fd, &rfds);
        struct timeval tv = {0, 50000}; /* 50ms */

        int sel = select(fd + 1, &rfds, NULL, NULL, &tv);
        if (sel > 0 && FD_ISSET(fd, &rfds)) {
            char chunk[256];
            ssize_t n = read(fd, chunk, sizeof(chunk));
            if (n == 0) {
                eof_reached = 1;
            } else if (n > 0) {
                for (ssize_t i = 0; i < n; i++) {
                    char c = chunk[i];
                    if (c == '\r') {
                        line_buf[line_len] = '\0';
                        if (line_len > 0) {
                            if (replace_last) {
                                tui_log_update_last(&g_log, "%s", line_buf);
                            } else {
                                tui_log_add(&g_log, "%s", line_buf);
                                replace_last = 1;
                            }
                        }
                        line_len = 0;
                    } else if (c == '\n') {
                        line_buf[line_len] = '\0';
                        if (replace_last) {
                            tui_log_update_last(&g_log, "%s", line_buf);
                            replace_last = 0;
                        } else if (line_len > 0) {
                            tui_log_add(&g_log, "%s", line_buf);
                        }
                        line_len = 0;
                    } else if ((unsigned char)c >= 32 && line_len < TUI_MAX_LINE_LEN - 1) {
                        line_buf[line_len++] = c;
                    }
                }
            }
        } else if (sel < 0 && errno != EINTR) {
            eof_reached = 1;
        }

        TuiEvent ev = tui_poll_event(0);
        if (ev.type == TUI_EVENT_MOUSE_SCROLL_UP) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, 3, rows - 8);
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_DOWN) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, -3, rows - 8);
        }

        TuiView view = {
            .title = APP_TITLE,
            .subtitle = APP_SUBTITLE,
            .context = context,
            .section_title = "Live Output (Sticky Header active - Scroll wheel to inspect)",
            .items = NULL,
            .item_count = 0,
            .selected_idx = -1,
            .log = &g_log,
            .prompt_label = "Status",
            .input_buf = "Downloading / processing... please wait",
            .cursor_pos = 0,
            .show_cursor = 0,
            .status_hint = "Scroll wheel to browse output | Resize window anytime",
            .toast = NULL,
            .toast_is_error = 0
        };
        tui_render(&view);
    }

    if (line_len > 0) {
        line_buf[line_len] = '\0';
        if (replace_last) {
            tui_log_update_last(&g_log, "%s", line_buf);
        } else {
            tui_log_add(&g_log, "%s", line_buf);
        }
    }

    int status = pclose(fp);
    return (status == 0) ? 0 : -1;
}

static void wait_for_continue(const char *context, const char *toast, int is_error) {
    while (1) {
        TuiView view = {
            .title = APP_TITLE,
            .subtitle = APP_SUBTITLE,
            .context = context,
            .section_title = "Download finished - review output above",
            .items = NULL,
            .item_count = 0,
            .selected_idx = -1,
            .log = &g_log,
            .prompt_label = "Done",
            .input_buf = "Press ENTER (or click) to clear log & return to menu",
            .cursor_pos = 0,
            .show_cursor = 0,
            .status_hint = "Enter / Click to clear & return | Scroll wheel to review | Ctrl+C Exit",
            .toast = toast,
            .toast_is_error = is_error
        };
        tui_render(&view);

        TuiEvent ev = tui_poll_event(100);
        if (ev.type == TUI_EVENT_ENTER || ev.type == TUI_EVENT_ESC ||
            ev.type == TUI_EVENT_MOUSE_CLICK) {
            tui_log_clear(&g_log);
            return;
        }
        if (ev.type == TUI_EVENT_CTRL_C) {
            exit(0);
        }
        if (ev.type == TUI_EVENT_MOUSE_SCROLL_UP) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, 3, rows - 8);
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_DOWN) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&g_log, -3, rows - 8);
        }
    }
}

void display_downloaded_files(Platform platform) {
    char target_dir[MAX_PATH_LEN];
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    tui_log_add(&g_log, "[FILES] Downloaded files in '%s%s':", target_dir, PATHSEP);

    char command[BUFFER_SIZE];
    #ifdef _WIN32
        snprintf(command, sizeof(command), "dir /b \"%s\" 2>nul", target_dir);
    #else
        snprintf(command, sizeof(command), "ls -lh \"%s\" 2>/dev/null", target_dir);
    #endif

    FILE *fp = popen(command, "r");
    if (fp) {
        char line[TUI_MAX_LINE_LEN];
        while (fgets(line, sizeof(line), fp) != NULL) {
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
            if (line[0] != '\0') {
                tui_log_add(&g_log, "  %s", line);
            }
        }
        pclose(fp);
    }
}

void download_video(const char *url, Platform platform, VideoFormatChoice format, QualityChoice quality) {
    char command[BUFFER_SIZE];
    char target_dir[MAX_PATH_LEN];
    char context[512];
    const char *ext = get_video_extension(format);
    const char *quality_str = get_quality_str(quality, 1);
    const char *post_flag = (format == VIDEO_MP4) ? "--merge-output-format" : "--recode-video";

    create_platform_directory(platform);
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    snprintf(context, sizeof(context), "Downloading Video | %s | Format: %s | Folder: %s",
             get_platform_name(platform), ext, target_dir);

    tui_log_add(&g_log, "[INFO] Downloading video from %s (%s)...", get_platform_name(platform), ext);

    snprintf(command, sizeof(command),
        "yt-dlp --newline -f \"%s\" %s %s -o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
        quality_str, post_flag, ext, target_dir, PATHSEP, url);

    int result = run_streaming_command(context, command);
    if (result == 0) {
        tui_log_add(&g_log, "[OK] Video downloaded successfully to '%s%s'", target_dir, PATHSEP);
        tui_history_add("[OK] VIDEO (%s, %s) -> %s", get_platform_name(platform), ext, url);
        display_downloaded_files(platform);
        wait_for_continue(context, "[OK] Video download completed!", 0);
    } else {
        tui_log_add(&g_log, "[ERROR] Download failed. Check the URL or ensure the content is public.");
        tui_history_add("[ERROR] VIDEO (%s, %s) -> %s", get_platform_name(platform), ext, url);
        wait_for_continue(context, "[ERROR] Video download failed.", 1);
    }
}

void download_audio(const char *url, Platform platform, AudioFormatChoice format, QualityChoice quality) {
    char command[BUFFER_SIZE];
    char target_dir[MAX_PATH_LEN];
    char context[512];
    const char *ext = get_audio_extension(format);
    const char *quality_str = get_quality_str(quality, 0);

    create_platform_directory(platform);
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    snprintf(context, sizeof(context), "Downloading Audio | %s | %s (%s kbps) | Folder: %s",
             get_platform_name(platform), ext, quality_str, target_dir);

    tui_log_add(&g_log, "[INFO] Downloading audio from %s (%s, %s kbps)...",
                get_platform_name(platform), ext, quality_str);

    if (format == AUDIO_FLAC) {
        snprintf(command, sizeof(command),
            "yt-dlp --newline -x --audio-format flac "
            "-o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
            target_dir, PATHSEP, url);
    } else {
        snprintf(command, sizeof(command),
            "yt-dlp --newline -x --audio-format %s --audio-quality %sK "
            "-o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
            ext, quality_str, target_dir, PATHSEP, url);
    }

    int result = run_streaming_command(context, command);
    if (result == 0) {
        tui_log_add(&g_log, "[OK] Audio downloaded successfully to '%s%s'", target_dir, PATHSEP);
        tui_history_add("[OK] AUDIO (%s, %s %skbps) -> %s",
                        get_platform_name(platform), ext, quality_str, url);
        display_downloaded_files(platform);
        wait_for_continue(context, "[OK] Audio download completed!", 0);
    } else {
        tui_log_add(&g_log, "[ERROR] Download failed. Check the URL or your internet connection.");
        tui_history_add("[ERROR] AUDIO (%s, %s) -> %s", get_platform_name(platform), ext, url);
        wait_for_continue(context, "[ERROR] Audio download failed.", 1);
    }
}

int handle_video_download(const char *url, Platform platform) {
    static const TuiMenuItem video_formats[] = {
        {VIDEO_MP4,  "MP4",  "Universal compatibility"},
        {VIDEO_WEBM, "WEBM", "High quality"},
        {VIDEO_AVI,  "AVI",  "Legacy / DVD"},
        {VIDEO_MOV,  "MOV",  "macOS"},
        {VIDEO_BACK, "Back", "Return to main menu"}
    };
    static const TuiMenuItem video_qualities[] = {
        {QUALITY_BEST,   "BEST",   "4K/HDR (500MB-2GB)"},
        {QUALITY_HIGH,   "HIGH",   "1080p (200-500MB)"},
        {QUALITY_MEDIUM, "MEDIUM", "720p (100-200MB)"},
        {QUALITY_LOW,    "LOW",    "480p (50-100MB)"},
        {QUALITY_BACK,   "Back",   "Choose another format"}
    };

    char ctx[256];
    while (1) {
        snprintf(ctx, sizeof(ctx), "Video > Format | Platform: %s | URL: %s",
                 get_platform_name(platform), url);
        int fmt = run_menu(ctx, "Choose VIDEO format:", video_formats, 5);
        if (fmt == -2) return -2;
        if (fmt == VIDEO_BACK) return 0;

        snprintf(ctx, sizeof(ctx), "Video > Quality | Platform: %s | Format: %s",
                 get_platform_name(platform), get_video_extension((VideoFormatChoice)fmt));
        int qual = run_menu(ctx, "Choose VIDEO quality / resolution:", video_qualities, 5);
        if (qual == -2) return -2;
        if (qual == QUALITY_BACK) continue;

        download_video(url, platform, (VideoFormatChoice)fmt, (QualityChoice)qual);
        return 0;
    }
}

int handle_audio_download(const char *url, Platform platform) {
    static const TuiMenuItem audio_formats[] = {
        {AUDIO_MP3,  "MP3",  "Standard - universal"},
        {AUDIO_M4A,  "M4A",  "Apple / iTunes"},
        {AUDIO_WAV,  "WAV",  "Lossless - editing"},
        {AUDIO_OPUS, "OPUS", "Modern compressed"},
        {AUDIO_FLAC, "FLAC", "Lossless - premium"},
        {AUDIO_BACK, "Back", "Return to main menu"}
    };
    static const TuiMenuItem audio_qualities[] = {
        {QUALITY_BEST,   "BEST",   "320 kbps"},
        {QUALITY_HIGH,   "HIGH",   "256 kbps"},
        {QUALITY_MEDIUM, "MEDIUM", "192 kbps"},
        {QUALITY_LOW,    "LOW",    "128 kbps"},
        {QUALITY_BACK,   "Back",   "Choose another format"}
    };

    char ctx[256];
    while (1) {
        snprintf(ctx, sizeof(ctx), "Audio > Format | Platform: %s | URL: %s",
                 get_platform_name(platform), url);
        int fmt = run_menu(ctx, "Choose AUDIO format:", audio_formats, 6);
        if (fmt == -2) return -2;
        if (fmt == AUDIO_BACK) return 0;

        snprintf(ctx, sizeof(ctx), "Audio > Quality | Platform: %s | Format: %s",
                 get_platform_name(platform), get_audio_extension((AudioFormatChoice)fmt));
        int qual = run_menu(ctx, "Choose AUDIO bitrate:", audio_qualities, 5);
        if (qual == -2) return -2;
        if (qual == QUALITY_BACK) continue;

        download_audio(url, platform, (AudioFormatChoice)fmt, (QualityChoice)qual);
        return 0;
    }
}

static void show_session_log(void) {
    TuiLog hist_view;
    tui_log_init(&hist_view);
    int count = tui_history_count();
    if (count == 0) {
        tui_log_add(&hist_view, "[INFO] No downloads recorded in this session yet.");
    } else {
        for (int i = 0; i < count; i++) {
            tui_log_add(&hist_view, "%s", tui_history_get(i));
        }
    }

    while (1) {
        TuiView view = {
            .title = APP_TITLE,
            .subtitle = APP_SUBTITLE,
            .context = "Session Log",
            .section_title = "Session Download History:",
            .items = NULL,
            .item_count = 0,
            .selected_idx = -1,
            .log = &hist_view,
            .prompt_label = "Log",
            .input_buf = "Press ENTER, ESC, or click to return to menu",
            .cursor_pos = 0,
            .show_cursor = 0,
            .status_hint = "Enter / Esc / Click to return | Up/Down or Scroll wheel | Ctrl+C Exit",
            .toast = NULL,
            .toast_is_error = 0
        };
        tui_render(&view);

        TuiEvent ev = tui_poll_event(100);
        if (ev.type == TUI_EVENT_ENTER || ev.type == TUI_EVENT_ESC ||
            ev.type == TUI_EVENT_MOUSE_CLICK) {
            return;
        }
        if (ev.type == TUI_EVENT_CTRL_C) {
            exit(0);
        }
        if (ev.type == TUI_EVENT_MOUSE_SCROLL_UP || ev.type == TUI_EVENT_UP) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&hist_view, 1, rows - 6);
        } else if (ev.type == TUI_EVENT_MOUSE_SCROLL_DOWN || ev.type == TUI_EVENT_DOWN) {
            int rows, cols;
            tui_get_size(&rows, &cols);
            tui_log_scroll(&hist_view, -1, rows - 6);
        }
    }
}

int main(void) {
    char url[MAX_URL_LEN];
    create_downloads_directory();
    tui_log_init(&g_log);

    if (tui_init() != 0) {
        fprintf(stderr, "Error: interactive TTY required for TUI mode.\n");
        return 1;
    }

    tui_log_add(&g_log, "[INFO] Ready (yt-dlp + ffmpeg). Click options, type a number, or use arrows.");

    static const TuiMenuItem main_menu[] = {
        {VIDEO,    "VIDEO", "mp4 / webm / avi / mov"},
        {AUDIO,    "AUDIO", "mp3 / m4a / wav / opus / flac"},
        {VIEW_LOG, "LOG",   "View session download history"},
        {EXIT_APP, "Exit",  "Exit and preserve session history"}
    };

    while (1) {
        int choice = run_menu("Main Menu | Ready", "Choose download type:", main_menu, 4);
        if (choice == -2 || choice == EXIT_APP) {
            break;
        }
        if (choice == VIEW_LOG) {
            show_session_log();
            continue;
        }

        const char *mode_ctx = (choice == VIDEO) ? "Video > Enter URL" : "Audio > Enter URL";
        int url_res = prompt_url(mode_ctx, url, sizeof(url));
        if (url_res == -2) break;
        if (url_res == -1) continue;

        Platform platform = detect_platform(url);
        if (platform == PLATFORM_OTHER) {
            tui_log_add(&g_log, "[WARNING] Unrecognized platform; downloading to '%s%sother'",
                        DOWNLOADS_DIR, PATHSEP);
        } else {
            tui_log_add(&g_log, "[INFO] Detected platform: %s (folder: %s%s%s)",
                        get_platform_name(platform), DOWNLOADS_DIR, PATHSEP, get_platform_folder(platform));
        }

        int sub_res = 0;
        if (choice == VIDEO) {
            sub_res = handle_video_download(url, platform);
        } else if (choice == AUDIO) {
            sub_res = handle_audio_download(url, platform);
        }
        if (sub_res == -2) break;
    }

    tui_shutdown();
    return 0;
}
