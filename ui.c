#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#include "ui.h"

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
#else
void enableAnsi(void) {}
void enableUtf8(void) {}
#endif

/* Alternate screen: no scrollback, original terminal restored on exit. */
static int inAltScreen = 0;

void leaveAltScreen(void) {
    if (!inAltScreen)
        return;
    inAltScreen = 0;
    printf("\033[?1049l");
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

int readInt(const char *prompt, int lo, int hi) {
    char buf[64];
    char *end;
    while (1) {
        printf(TEAL "%s" RESET, prompt);
        if (!readLine(buf, sizeof(buf)))
            exit(0);
        long v = strtol(buf, &end, 10);
        if (end == buf || *end != '\0') {
            printf("Invalid input. Enter a number.\n");
            continue;
        }
        if (v < lo || v > hi) {
            printf("Value must be between %d and %d.\n", lo, hi);
            continue;
        }
        return (int)v;
    }
}

void readName(char *name) {
    while (1) {
        printf(TEAL "Enter patient name: " RESET);
        if (!readLine(name, NAME_LEN))
            exit(0);
        int blank = 1;
        for (int i = 0; name[i]; i++)
            if (name[i] != ' ' && name[i] != '\t')
                blank = 0;
        if (blank) {
            printf("Name cannot be empty.\n");
            continue;
        }
        return;
    }
}

// Visual Enhancement

static void rgb(int r, int g, int b) {
    printf("\033[38;2;%d;%d;%dm", r, g, b);
}

static void gradientLine(const char *s, int r1, int g1, int b1,
                                         int r2, int g2, int b2) {
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        float t = n > 1 ? (float)i / (n - 1) : 0;
        rgb(r1 + (int)((r2 - r1) * t),
            g1 + (int)((g2 - g1) * t),
            b1 + (int)((b2 - b1) * t));
        putchar(s[i]);
    }
    printf(RESET "\n");
}

void printBanner(void) {
    gradientLine(" _____ ____  ___    _    ____ _____ ", 255,  80, 120, 120,  90, 255);
    gradientLine("|_   _|  _ \\|_ _|  / \\  / ___| ____|", 240,  90, 140, 100, 110, 255);
    gradientLine("  | | | |_) || |  / _ \\| |  _|  _|  ", 225, 100, 160,  80, 130, 255);
    gradientLine("  | | |  _ < | | / ___ \\ |_| | |___ ", 210, 110, 180,  60, 150, 255);
    gradientLine("  |_| |_| \\_\\___/_/   \\_\\____|_____|", 195, 120, 200,  40, 170, 255);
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

void printHeader(void) {
    printf(GREY "%-6s %-22s %-5s %-12s %-8s\n", "ID", "Name", "Age", "Priority", "Arrival");
    printf("------------------------------------------------------------\n" RESET);
}

void printPatient(Patient p) {
    printf("%-6d %-22s %-5d ", p.id, p.name, p.age);
    printBadge(p.priority);
    printf("#%-7d\n", p.seq + 1);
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
#endif

#define MENU_NUM_W  4   /* " 10 "                     */
#define MENU_TEXT_W 32  /* " Display all waiting ... " */

static void repeat(const char *s, int n) {
    while (n-- > 0)
        fputs(s, stdout);
}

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
        "Display heap array",
        "Add randomized patient",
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