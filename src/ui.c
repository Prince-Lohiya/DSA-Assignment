#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#include <sys/ioctl.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#include "ui.h"

#if USE_UNICODE
#define BODY_TOP_ROW 9
#else
#define BODY_TOP_ROW 8
#endif

static int lastScrollRows = 0;

#ifdef _WIN32
void enableAnsi(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004);
}
void enableUtf8(void) {
    SetConsoleOutputCP(65001);
}
static int getTermRows(void) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    return 0;
}
#else
void enableAnsi(void) {}
void enableUtf8(void) {}
static int getTermRows(void) {
    struct winsize ws;
    if (isatty(STDOUT_FILENO) && ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0)
        return (int)ws.ws_row;
    return 0;
}
#endif

/* Alternate screen: no scrollback, original terminal restored on exit. */
static int inAltScreen = 0;

void leaveAltScreen(void) {
    if (!inAltScreen)
        return;
    inAltScreen = 0;
    lastScrollRows = 0;
    printf("\033[?25h\033[r\033[?1049l");
    fflush(stdout);
}

static void onInterrupt(int sig) {
    (void)sig;
    exit(130); /* atexit() restores the screen */
}

void enterAltScreen(void) {
    if (inAltScreen)
        return;
    inAltScreen = 1;
    printf("\033[?1049h\033[2J\033[H");
    fflush(stdout);
    atexit(leaveAltScreen);
    signal(SIGINT, onInterrupt);
}

void clearScreen(void) {
    printf("\033[2J\033[H");
}

void clearBody(void) {
    int rows = getTermRows();
    if (rows >= BODY_TOP_ROW + 4) {
        if (rows != lastScrollRows) {
            printf("\033[%d;%dr", BODY_TOP_ROW, rows);
            lastScrollRows = rows;
        }
    } else if (lastScrollRows != 0) {
        printf("\033[r");
        lastScrollRows = 0;
    }
    printf("\033[%d;1H\033[J", BODY_TOP_ROW);
}

const char *levelName[] = {
    "", "Critical", "Emergency", "Urgent", "Less Urgent", "Non-Urgent"
};

// Input Helpers

int readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    return 1;
}

static int readIntCore(const char *prompt, int lo, int hi,
                       int allowCancel, int hasDefault, int defaultVal, int *out) {
    char buf[64];
    char *end;
    while (1) {
        printf(TEAL "%s" RESET, prompt);
        if (!readLine(buf, sizeof(buf)))
            exit(0);
        char *p = buf;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0') {
            if (hasDefault) {
                *out = defaultVal;
                return 1;
            }
            if (allowCancel)
                return 0;
            printf("Invalid input. Enter a number.\n");
            continue;
        }
        if (allowCancel && (p[0] == 'q' || p[0] == 'Q')) {
            char *q = p + 1;
            while (*q == ' ' || *q == '\t')
                q++;
            if (*q == '\0')
                return 0;
        }
        long v = strtol(p, &end, 10);
        while (*end == ' ' || *end == '\t')
            end++;
        if (end == p || *end != '\0') {
            printf("Invalid input. Enter a number.\n");
            continue;
        }
        if (allowCancel && lo > 0 && v == 0)
            return 0;
        if (v < lo || v > hi) {
            printf("Value must be between %d and %d.\n", lo, hi);
            continue;
        }
        *out = (int)v;
        return 1;
    }
}

int readInt(const char *prompt, int lo, int hi) {
    int v = 0;
    readIntCore(prompt, lo, hi, 0, 0, 0, &v);
    return v;
}

int readIntCancel(const char *prompt, int lo, int hi, int *out) {
    return readIntCore(prompt, lo, hi, 1, 0, 0, out);
}

int readIntDefault(const char *prompt, int lo, int hi, int defaultVal, int *out) {
    return readIntCore(prompt, lo, hi, 1, 1, defaultVal, out);
}

int readNameCancel(char *name) {
    printf(TEAL "Enter patient name (Enter to cancel): " RESET);
    if (!readLine(name, NAME_LEN))
        exit(0);
    for (int i = 0; name[i]; i++) {
        if (name[i] != ' ' && name[i] != '\t')
            return 1;
    }
    return 0;
}

// Visual Enhancement

static void rgb(int r, int g, int b) {
    printf("\033[38;2;%d;%d;%dm", r, g, b);
}

static int utf8Len(const char *s) {
    int count = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if ((*p & 0xC0) != 0x80)
            count++;
    }
    return count;
}

static void gradientLine(const char *s, int r1, int g1, int b1,
                                         int r2, int g2, int b2) {
    int total = utf8Len(s);
    int col = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        float t = total > 1 ? (float)col / (total - 1) : 0.0f;
        rgb(r1 + (int)((r2 - r1) * t),
            g1 + (int)((g2 - g1) * t),
            b1 + (int)((b2 - b1) * t));
        putchar(*p++);
        while ((*p & 0xC0) == 0x80)
            putchar(*p++);
        col++;
    }
    printf(RESET "\n");
}

void printBanner(void) {
#if USE_UNICODE
    gradientLine("████████╗ ██████╗ ██╗ █████╗  ██████╗ ███████╗", 255,  80, 120, 120,  90, 255);
    gradientLine("╚══██╔══╝ ██╔══██╗██║██╔══██╗██╔════╝ ██╔════╝", 242,  88, 136, 104, 106, 255);
    gradientLine("   ██║    ██████╔╝██║███████║██║  ███╗█████╗  ", 229,  96, 152,  88, 122, 255);
    gradientLine("   ██║    ██╔══██╗██║██╔══██║██║   ██║██╔══╝  ", 216, 104, 168,  72, 138, 255);
    gradientLine("   ██║    ██║  ██║██║██║  ██║╚██████╔╝███████╗", 203, 112, 184,  56, 154, 255);
    gradientLine("   ╚═╝    ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝ ╚═════╝ ╚══════╝", 190, 120, 200,  40, 170, 255);
#else
    gradientLine(" _____ ____  ___    _    ____ _____ ", 255,  80, 120, 120,  90, 255);
    gradientLine("|_   _|  _ \\|_ _|  / \\  / ___| ____|", 240,  90, 140, 100, 110, 255);
    gradientLine("  | | | |_) || |  / _ \\| |  _|  _|  ", 225, 100, 160,  80, 130, 255);
    gradientLine("  | | |  _ < | | / ___ \\ |_| | |___ ", 210, 110, 180,  60, 150, 255);
    gradientLine("  |_| |_| \\_\\___/_/   \\_\\____|_____|", 195, 120, 200,  40, 170, 255);
#endif
    printf(GREY "  Hospital Emergency Triage  -  heap-powered priority queue\n\n" RESET);
}

void spinner(const char *msg, int frames) {
#if USE_UNICODE
    static const char *f[] = {"⠋","⠙","⠹","⠸","⠼","⠴","⠦","⠧","⠇","⠏"};
    const int n = 10;
    const char *done = "\033[32m✔\033[0m";
#else
    static const char *f[] = {"|", "/", "-", "\\"};
    const int n = 4;
    const char *done = "\033[32m+\033[0m";
#endif
    for (int i = 0; i < frames; i++) {
        printf("\r" TEAL "%s" RESET " %s", f[i % n], msg);
        fflush(stdout);
        SLEEP_MS(80);
    }
    printf("\r%s %s\n", done, msg);
}

void printBadge(int p) {
    static const char *bg[] = {
        "",
        P_RED,   
        P_ORANGE, 
        P_YELLOW,
        P_GREEN,
        P_GREY  
    };
    printf("%s %-11s " RESET, bg[p], levelName[p]);
}

void printPriorityGuide(void) {
    for (int i = 1; i <= 5; i++) {
        printf("  %d - ", i);
        printBadge(i);
        printf("\n");
    }
}

/* Box-drawing characters (falls back to ASCII when USE_UNICODE is 0) */
#if USE_UNICODE
#define B_TL "╭"
#define B_TR "╮"
#define B_BL "╰"
#define B_BR "╯"
#define B_H  "─"
#define B_V  "│"
#define B_TD "┬"
#define B_TU "┴"
#define B_LT "├"
#define B_RT "┤"
#define B_CR "┼"
#define T_L  "┌"
#define T_R  "┐"
#define T_BR "┘"
#define T_H  "─"
#define T_T  "┴"
#define BAR_ON  "█"
#define BAR_OFF "░"
#else
#define B_TL "+"
#define B_TR "+"
#define B_BL "+"
#define B_BR "+"
#define B_H  "-"
#define B_V  "|"
#define B_TD "+"
#define B_TU "+"
#define B_LT "+"
#define B_RT "+"
#define B_CR "+"
#define T_L  "+"
#define T_R  "+"
#define T_BR "+"
#define T_H  "-"
#define T_T  "+"
#define BAR_ON  "#"
#define BAR_OFF "-"
#endif

static void repeat(const char *s, int n) {
    while (n-- > 0)
        fputs(s, stdout);
}

static void spaces(int n) {
    while (n-- > 0)
        putchar(' ');
}

static const char *prioFg(int p) {
    static const char *fg[] = {
        "", "\033[91m", "\033[33m", "\033[93m", "\033[92m", "\033[90m"
    };
    return (p >= 1 && p <= 5) ? fg[p] : "";
}

void printStatusBar(Heap *h) {
    int counts[6] = {0};
    for (int i = 0; i < h->size; i++) {
        int p = h->data[i].priority;
        if (p >= 1 && p <= 5)
            counts[p]++;
    }
    const int barW = 10;
    int filled = (h->size * barW + MAX - 1) / MAX;
    if (h->size == 0)
        filled = 0;

    printf("  " TEAL "Queue" RESET " " GREY "[" RESET);
    printf(TEAL);
    repeat(BAR_ON, filled);
    printf(GREY);
    repeat(BAR_OFF, barW - filled);
    printf(GREY "]" RESET " %d/%d", h->size, MAX);

    Patient next;
    if (peekMin(h, &next)) {
        printf("   " GREY "|" RESET "   " TEAL "Next:" RESET " #%d %s (%s%s" RESET ")",
               next.id, next.name, prioFg(next.priority), levelName[next.priority]);
    } else {
        printf("   " GREY "|" RESET "   " GREY "Next: Queue empty" RESET);
    }
    printf("\n  " GREY "Priorities:" RESET);
    for (int p = 1; p <= 5; p++)
        printf("  %sP%d:%d" RESET, prioFg(p), p, counts[p]);
    printf("\n");
}

static const int TABLE_COLS[] = {8, 24, 7, 15, 10};
static const int TABLE_NCOLS  = (int)(sizeof(TABLE_COLS) / sizeof(TABLE_COLS[0]));

static void tableRule(const char *l, const char *mid, const char *r) {
    printf(GREY "%s", l);
    for (int i = 0; i < TABLE_NCOLS; i++) {
        repeat(B_H, TABLE_COLS[i]);
        printf("%s", i + 1 < TABLE_NCOLS ? mid : r);
    }
    printf(RESET "\n");
}

static void formatTableName(const char *src, char *dst, int width) {
    int len = (int)strlen(src);
    if (len <= width) {
        snprintf(dst, (size_t)width + 1, "%s", src);
    } else {
        snprintf(dst, (size_t)width + 1, "%.*s...", width - 3, src);
    }
}

void printHeader(void) {
    tableRule(B_TL, B_TD, B_TR);
    printf(GREY B_V RESET GREY " %-6s " GREY B_V RESET GREY " %-22s "
           GREY B_V RESET GREY " %-5s " GREY B_V RESET GREY " %-13s "
           GREY B_V RESET GREY " %-8s " GREY B_V RESET "\n",
           "ID", "Name", "Age", "Priority", "Arrival");
    tableRule(B_LT, B_CR, B_RT);
}

void printPatient(Patient p) {
    char shortName[23];
    formatTableName(p.name, shortName, 22);
    printf(GREY B_V RESET " %-6d " GREY B_V RESET " %-22s "
           GREY B_V RESET " %-5d " GREY B_V RESET " ",
           p.id, shortName, p.age);
    printBadge(p.priority);
    printf(" " GREY B_V RESET " #%-7d " GREY B_V RESET "\n", p.seq + 1);
}

void printTableFooter(void) {
    tableRule(B_BL, B_TU, B_BR);
}

void printHeapTree(Heap *h) {
    const int slotW = 9;
    int maxDepth = 0;
    while (((1 << (maxDepth + 1)) - 1) < h->size)
        maxDepth++;

    printf("Heap tree (%d waiting):\n\n", h->size);
    for (int d = 0; d <= maxDepth; d++) {
        int slots = 1 << d;
        int span = slotW * (1 << (maxDepth - d));
        int firstIdx = slots - 1;
        int cursor = 0;

        for (int k = 0; k < slots; k++) {
            int idx = firstIdx + k;
            if (idx >= h->size)
                break;
            char idBuf[16];
            char pBuf[8];
            int idLen = snprintf(idBuf, sizeof(idBuf), "%d", h->data[idx].id);
            int pLen  = snprintf(pBuf, sizeof(pBuf), "/P%d", h->data[idx].priority);
            int len = idLen + pLen;
            int center = k * span + span / 2;
            int start = center - len / 2;
            if (start > cursor)
                spaces(start - cursor);
            printf("%s%s%s" RESET, idBuf, prioFg(h->data[idx].priority), pBuf);
            cursor = start + len;
        }
        printf("\n");

        if (d < maxDepth && 2 * firstIdx + 1 < h->size) {
            int childSpan = slotW * (1 << (maxDepth - d - 1));
            int bCursor = 0;
            printf(GREY);
            for (int k = 0; k < slots; k++) {
                int idx = firstIdx + k;
                int leftIdx = 2 * idx + 1;
                if (leftIdx >= h->size)
                    break;
                int rightIdx = leftIdx + 1;
                int pCenter = k * span + span / 2;
                int lCenter = (2 * k) * childSpan + childSpan / 2;
                int rCenter = (2 * k + 1) * childSpan + childSpan / 2;

                if (lCenter > bCursor)
                    spaces(lCenter - bCursor);
                fputs(T_L, stdout);
                repeat(T_H, pCenter - lCenter - 1);
                if (rightIdx < h->size) {
                    fputs(T_T, stdout);
                    repeat(T_H, rCenter - pCenter - 1);
                    fputs(T_R, stdout);
                    bCursor = rCenter + 1;
                } else {
                    fputs(T_BR, stdout);
                    bCursor = pCenter + 1;
                }
            }
            printf(RESET "\n");
        }
    }
}

#define MENU_NUM_W  4   /* " 10 "                     */
#define MENU_TEXT_W 32  /* " Display all waiting ... " */

static void menuRule(const char *l, const char *mid, const char *r) {
    printf(GREY "%s", l);
    repeat(B_H, MENU_NUM_W);
    printf("%s", mid);
    repeat(B_H, MENU_TEXT_W);
    printf("%s" RESET "\n", r);
}

static void menuRow(int n, const char *text) {
    printf(GREY B_V RESET TEAL " %2d " RESET GREY B_V RESET " %-*s " GREY B_V RESET "\n",
           n, MENU_TEXT_W - 2, text);
}

void printMenu(void) {
    static const char *items[] = {
        "Admit new patient",
        "Treat next patient",
        "View next patient",
        "Search patient by ID",
        "Change patient priority",
        "Remove patient from queue",
        "Display all waiting patients",
        "Display heap tree / array",
        "Add randomized patients",
        "Exit"
    };
    const int count = (int)(sizeof(items) / sizeof(items[0]));
    const int total = MENU_NUM_W + 1 + MENU_TEXT_W;

    printf("\n" GREY B_TL);
    repeat(B_H, total);
    printf(B_TR RESET "\n");

    printf(GREY B_V RESET RED " %-*s " RESET GREY B_V RESET "\n",
           total - 2, "HOSPITAL EMERGENCY TRIAGE");

    menuRule(B_LT, B_TD, B_RT);
    for (int i = 0; i < count; i++)
        menuRow(i + 1, items[i]);
    menuRule(B_BL, B_TU, B_BR);
    printf("\n");
}

void waitForEnter(void) {
    char buf[64];
    printf("\n" GREY "Press Enter to continue..." RESET);
    readLine(buf, sizeof(buf));
}

static void shuffleRows(int *order, int count) {
    for (int i = count - 1; i > 0; i--) {
        unsigned int r = (((unsigned int)rand() & 0x7FFFu) << 15)
                       | ((unsigned int)rand() & 0x7FFFu);
        int j = (int)(r % (unsigned int)(i + 1));
        int t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
}

static void vaporizeRowsFallback(int rows) {
    if (rows <= 0)
        return;
    if (rows > 200)
        rows = 200;
    int order[200];
    for (int i = 0; i < rows; i++)
        order[i] = i + 1;
    shuffleRows(order, rows);

    const int waves = 12;
    for (int w = 0; w < waves; w++) {
        int lo = (w * rows) / waves;
        int hi = ((w + 1) * rows) / waves;
        for (int i = lo; i < hi; i++)
            printf("\033[%d;1H\033[2K", order[i]);
        fflush(stdout);
        SLEEP_MS(30);
    }
}

void vaporizeExit(void) {
#if USE_UNICODE
    const char *spark = "\033[38;2;160;120;235m▒";
    const char *fade  = "\033[90m░";
#else
    const char *spark = "\033[38;2;160;120;235m:";
    const char *fade  = "\033[90m.";
#endif

#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (!GetConsoleMode(hOut, &mode))
        return;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi))
        return;

    int w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    if (w <= 0 || h <= 0)
        return;

    printf("\033[?25l\033[r");
    fflush(stdout);

    typedef struct { short r, c; } Cell;
    Cell *cells = (Cell *)malloc((size_t)w * (size_t)h * sizeof(Cell));
    WCHAR *rowBuf = (WCHAR *)malloc((size_t)w * sizeof(WCHAR));
    int n = 0;

    if (cells != NULL && rowBuf != NULL) {
        for (int r = 0; r < h; r++) {
            COORD coord;
            coord.X = csbi.srWindow.Left;
            coord.Y = (SHORT)(csbi.srWindow.Top + r);
            DWORD readCount = 0;
            if (ReadConsoleOutputCharacterW(hOut, rowBuf, (DWORD)w, coord, &readCount)) {
                for (int c = 0; c < (int)readCount; c++) {
                    if (rowBuf[c] != L' ' && rowBuf[c] != 0) {
                        cells[n].r = (short)(r + 1);
                        cells[n].c = (short)(c + 1);
                        n++;
                    }
                }
            }
        }
    }
    free(rowBuf);

    if (cells != NULL && n > 0) {
        for (int i = n - 1; i > 0; i--) {
            unsigned int rnd = (((unsigned int)rand() & 0x7FFFu) << 15)
                             | ((unsigned int)rand() & 0x7FFFu);
            int j = (int)(rnd % (unsigned int)(i + 1));
            Cell t = cells[i];
            cells[i] = cells[j];
            cells[j] = t;
        }
        const int waves = 20;
        for (int s = 0; s < waves + 2; s++) {
            if (s >= 2) {
                int lo = ((s - 2) * n) / waves;
                int hi = ((s - 1) * n) / waves;
                printf(RESET);
                for (int i = lo; i < hi; i++)
                    printf("\033[%d;%dH ", cells[i].r, cells[i].c);
            }
            if (s >= 1 && s - 1 < waves) {
                int lo = ((s - 1) * n) / waves;
                int hi = (s * n) / waves;
                for (int i = lo; i < hi; i++)
                    printf("\033[%d;%dH%s", cells[i].r, cells[i].c, fade);
            }
            if (s < waves) {
                int lo = (s * n) / waves;
                int hi = ((s + 1) * n) / waves;
                for (int i = lo; i < hi; i++)
                    printf("\033[%d;%dH%s", cells[i].r, cells[i].c, spark);
            }
            fflush(stdout);
            SLEEP_MS(30);
        }
    } else {
        vaporizeRowsFallback(h);
    }
    free(cells);
#else
    (void)spark;
    (void)fade;
    int rows = getTermRows();
    if (rows <= 0)
        return;
    printf("\033[?25l\033[r");
    fflush(stdout);
    vaporizeRowsFallback(rows);
#endif
    printf(RESET "\033[2J\033[H\033[?25h");
    fflush(stdout);
}