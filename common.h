#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
#endif

#include "theme.h"

/* ---------------- ANSI COLOR PALETTE ---------------- */
#define CLR_RESET          "\033[0m"
#define CLR_BOLD           "\033[1m"
#define CLR_DIM            "\033[38;5;244m"

#define CLR_RED            "\033[38;5;203m"
#define CLR_GREEN          "\033[38;5;78m"
#define CLR_YELLOW         "\033[38;5;215m"
#define CLR_BLUE           "\033[38;5;75m"
#define CLR_MAGENTA        "\033[38;5;141m"
#define CLR_CYAN           "\033[38;5;215m"
#define CLR_WHITE          "\033[38;5;252m"
#define CLR_TEXT           "\033[38;5;252m"

#define CLR_BRIGHT_RED     "\033[38;5;203m"
#define CLR_BRIGHT_GREEN   "\033[38;5;78m"
#define CLR_BRIGHT_YELLOW  "\033[38;5;215m"
#define CLR_BRIGHT_BLUE    "\033[38;5;111m"
#define CLR_BRIGHT_MAGENTA "\033[38;5;141m"
#define CLR_BRIGHT_CYAN    "\033[38;5;215m"
#define CLR_BRIGHT_WHITE   "\033[1;38;5;255m"

/* Dynamic Theme Color Wrappers */
#define CLR_TH_PRIMARY     thPrimary()
#define CLR_TH_ACCENT      thAccent()
#define CLR_TH_HIGHLIGHT   thHighlight()

/* ---------------- CORE USER STRUCT ---------------- */
struct User {
    char fullName[50];
    char phone[25];
    char address[100];
    char username[30];
    char password[65]; /* MD5 / future SHA-256 hash */
    int role;          /* 1 = Admin, 2 = Citizen, 3 = Volunteer */
};

/* ---------------- CONSOLE & INPUT HELPERS ---------------- */
static inline void initConsoleUI(void) {
    initThemeConsole();
    setUITheme(THEME_MAIN);
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleTitleA("SDRM v4.5 - Smart Disaster & Rescue Management + DisEye AI");
#endif
}

static inline void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static inline void pauseScreen(void) {
    printf("\n%sPress any key to continue...%s", CLR_DIM, CLR_RESET);
    fflush(stdout);
#ifdef _WIN32
    _getch();
    printf("\n");
#else
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
#endif
}

static inline int safeIntInput(const char *prompt) {
    char buf[64];
    int val;
    if (prompt != NULL && prompt[0] != '\0') {
        printf("%s%s%s", CLR_BRIGHT_WHITE, prompt, CLR_RESET);
        fflush(stdout);
    }
    while (1) {
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        if (buf[0] == '\n' || buf[0] == '\r') continue;
        if (sscanf(buf, "%d", &val) == 1) return val;
        printf("%s[Error]: Invalid input! Please enter a valid number.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        if (prompt != NULL && prompt[0] != '\0') {
            printf("%s%s%s", CLR_BRIGHT_WHITE, prompt, CLR_RESET);
            fflush(stdout);
        }
    }
}

/* ---------------- UI COMPONENTS ---------------- */
static inline void printDivider(int width) {
    printf("%s", thPrimary());
    for (int i = 0; i < width; i++) printf("-");
    printf("%s\n", CLR_RESET);
}

static inline void printHeaderBox(const char *title, const char *subtitle) {
    printf("%s======================================================================%s\n",
           thPrimary(), CLR_RESET);
    printf("%s   %-64s%s\n", CLR_BOLD CLR_BRIGHT_WHITE, title, CLR_RESET);
    if (subtitle != NULL && subtitle[0] != '\0') {
        printf("%s   %-64s%s\n", thAccent(), subtitle, CLR_RESET);
    }
    printf("%s======================================================================%s\n",
           thPrimary(), CLR_RESET);
}

static inline void printSDRMLogo(void) {
    printf("%s", thPrimary());
    printf("   _____  ____   ____   __  __       ____   _       _____             \n");
    printf("  / ____||  _ \\ |  _ \\ |  \\/  |     |  _ \\ (_)     |  ___|            \n");
    printf(" | (___  | | | || |_) || \\  / |  +  | | | | _  ___ | |__  _   _  ___  \n");
    printf("  \\___ \\ | | | ||  _ < | |\\/| |     | | | || |/ __||  __|| | | |/ _ \\ \n");
    printf("  ____) || |_| || | \\ \\| |  | |     | |_| || |\\__ \\| |___| |_| |  __/ \n");
    printf(" |_____/ |____/ |_|  \\_\\_|  |_|     |____/ |_||___/|_____|\\__, |\\___| \n");
    printf("                                                           __/ |      \n");
    printf("                                                          |___/       \n");
    printf("%s", CLR_RESET);
    printf("%s   SMART DISASTER & RESCUE MANAGER v4.5  |  POWERED BY DISEYE AI%s\n",
           thHighlight(), CLR_RESET);
}

/* reverseRisk: 0 = High is Good, 1 = High is Risk */
static inline void printProgressBar(int percent, int width, int reverseRisk) {
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;

    int filled = (percent * width) / 100;
    const char *barColor = CLR_BRIGHT_GREEN;

    if (!reverseRisk) {
        if (percent < 35) barColor = CLR_BRIGHT_RED;
        else if (percent < 75) barColor = CLR_BRIGHT_YELLOW;
        else barColor = CLR_BRIGHT_GREEN;
    } else {
        if (percent >= 80) barColor = CLR_BRIGHT_RED;
        else if (percent >= 50) barColor = CLR_BRIGHT_YELLOW;
        else barColor = CLR_BRIGHT_GREEN;
    }

    printf("[%s", barColor);
    for (int i = 0; i < width; i++) {
        if (i < filled) printf("#");
        else printf(".");
    }
    printf("%s] %s%3d%%%s", CLR_RESET, CLR_BOLD, percent, CLR_RESET);
}

static inline void loadingScreen(const char *message) {
    clearScreen();
    printf("\n\n");
    printSDRMLogo();
    printf("\n%s      %s...%s\n\n", CLR_BRIGHT_WHITE, message, CLR_RESET);
    printf("      [");

    for (int i = 0; i < 40; i++) {
        if (i < 16) printf("%s#", thPrimary());
        else if (i < 30) printf("%s#", thAccent());
        else printf("%s#", CLR_BRIGHT_GREEN);
        fflush(stdout);
        for (volatile long long d = 0; d < 35000000; d++);
    }

    printf("%s] %s100%%%s\n\n", CLR_RESET, CLR_BRIGHT_GREEN CLR_BOLD, CLR_RESET);
    for (volatile long long d = 0; d < 180000000; d++);
}

/* ---------------- AUDIT LOGGER ---------------- */
static inline void logAuditEvent(const char *actor, const char *action) {
    FILE *fp = fopen("audit_log.txt", "a");
    if (fp == NULL) return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timeBuf[32];
    if (t != NULL) {
        strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", t);
    } else {
        strcpy(timeBuf, "2026-12-04 00:00:00");
    }

    fprintf(fp, "%s,%s,%s\n", timeBuf, actor, action);
    fclose(fp);
}

#endif