#ifndef TUI_H
#define TUI_H

#include <stddef.h>

#define TUI_MAX_LOG_LINES 500
#define TUI_MAX_LINE_LEN  512
#define TUI_MAX_MENU_ITEMS 12

typedef enum {
    TUI_EVENT_NONE = 0,
    TUI_EVENT_RESIZE,
    TUI_EVENT_KEY_CHAR,
    TUI_EVENT_ENTER,
    TUI_EVENT_BACKSPACE,
    TUI_EVENT_DELETE,
    TUI_EVENT_LEFT,
    TUI_EVENT_RIGHT,
    TUI_EVENT_UP,
    TUI_EVENT_DOWN,
    TUI_EVENT_HOME,
    TUI_EVENT_END,
    TUI_EVENT_PAGE_UP,
    TUI_EVENT_PAGE_DOWN,
    TUI_EVENT_ESC,
    TUI_EVENT_CTRL_C,
    TUI_EVENT_CTRL_U,
    TUI_EVENT_CTRL_K,
    TUI_EVENT_MOUSE_CLICK,
    TUI_EVENT_MOUSE_SCROLL_UP,
    TUI_EVENT_MOUSE_SCROLL_DOWN
} TuiEventType;

typedef struct {
    TuiEventType type;
    char ch;
    int mouse_x; /* 1-based column */
    int mouse_y; /* 1-based row */
    int mouse_btn;
} TuiEvent;

typedef struct {
    char lines[TUI_MAX_LOG_LINES][TUI_MAX_LINE_LEN];
    int count;
    int scroll_offset; /* lines scrolled up from bottom */
} TuiLog;

typedef struct {
    int id;
    char label[128];
    char desc[128];
} TuiMenuItem;

typedef struct {
    const char *title;
    const char *subtitle;
    const char *context;      /* Sticky header breadcrumb/context */
    const char *section_title;/* Optional title above menu/body */
    const TuiMenuItem *items;
    int item_count;
    int selected_idx;         /* Highlighted menu item (-1 if none) */
    const TuiLog *log;        /* Scrollable log/history viewport */
    const char *prompt_label; /* Bottom anchored prompt label, e.g. "Option" or "URL" */
    const char *input_buf;    /* Current text in anchored bottom input */
    int cursor_pos;           /* Cursor index in input_buf */
    int show_cursor;          /* 1 to show terminal cursor in input_buf */
    const char *status_hint;  /* Bottom-most status/shortcut bar */
    const char *toast;        /* Optional inline status/error message above prompt */
    int toast_is_error;
} TuiView;

/* Lifecycle */
int  tui_init(void);
void tui_shutdown(void);
void tui_get_size(int *rows, int *cols);

/* History preserved in standard terminal after exit */
void tui_history_add(const char *fmt, ...);
int  tui_history_count(void);
const char *tui_history_get(int index);

/* Scrollable log buffer */
void tui_log_init(TuiLog *log);
void tui_log_clear(TuiLog *log);
void tui_log_add(TuiLog *log, const char *fmt, ...);
void tui_log_update_last(TuiLog *log, const char *fmt, ...);
void tui_log_scroll(TuiLog *log, int delta, int viewport_rows);

/* Synchronized flicker-free rendering */
void tui_render(const TuiView *view);

/* Non-blocking / timeout-based input polling (returns TUI_EVENT_NONE on timeout) */
TuiEvent tui_poll_event(int timeout_ms);

/* Hit-testing helpers for mouse-based navigation */
int tui_hit_test_menu(const TuiView *view, int mouse_y);
int tui_hit_test_prompt(const TuiView *view, int mouse_x, int mouse_y);

#endif /* TUI_H */
