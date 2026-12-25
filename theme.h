#ifndef SDRM_THEME_H
#define SDRM_THEME_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <windows.h>
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
#endif

/* ========================================================================
   CLEAN NEUTRAL & SEMANTIC TOKENS (Calm, Cohesive, Zero Harsh Clash)
   ======================================================================== */
#define UI_RESET        "\033[0m"
#define UI_BOLD         "\033[1m"
#define UI_DIM          "\033[38;5;244m"
#define UI_TEXT         "\033[38;5;252m"
#define UI_TITLE        "\033[1;38;5;255m"

/* Semantic status only (used sparingly for state/alerts) */
#define UI_OK           "\033[38;5;78m"
#define UI_WARN         "\033[38;5;215m"
#define UI_DANGER       "\033[38;5;203m"
#define UI_INFO         "\033[38;5;110m"

/* ========================================================================
   MODULE THEME IDENTITIES
   ======================================================================== */
typedef enum {
    THEME_MAIN   = 0,
    THEME_FLOOD  = 1,
    THEME_DENGUE = 2,
    THEME_FIRE   = 3,
    THEME_AI     = 4,
    THEME_FORCE  = 5
} UITheme;

typedef struct {
    const char *name;
    const char *primary256;    /* Borders, main frame, key index */
    const char *accent256;     /* Section titles & subtitles */
    const char *badge256;      /* Soft tag / highlight (replaces harsh yellow) */
    const char *primary16;
    const char *accent16;
    const char *badge16;
} ProThemePalette;

/* Cohesive, balanced palettes: primary + soft accent + muted badge */
static const ProThemePalette PRO_PALETTES[] = {
    /* THEME_MAIN: Cool Slate-Blue Frame + Warm Muted Amber Accent */
    { "WARM AMBER",    "\033[38;5;215m", "\033[38;5;215m", "\033[38;5;215m", "\033[0;33m", "\033[0;33m", "\033[0;37m" },
    /* THEME_FLOOD: Deep Ocean Blue + Soft Sky Cyan */
    { "OCEAN CYAN",    "\033[38;5;32m",  "\033[38;5;81m",  "\033[38;5;117m", "\033[0;34m", "\033[0;36m", "\033[0;37m" },
    /* THEME_DENGUE: Clinical Teal + Soft Mint */
    { "CLINICAL MINT", "\033[38;5;30m",  "\033[38;5;79m",  "\033[38;5;115m", "\033[0;32m", "\033[0;36m", "\033[0;37m" },
    /* THEME_FIRE: Deep Crimson + Soft Coral */
    { "EMBER CORAL",   "\033[38;5;160m", "\033[38;5;209m", "\033[38;5;216m", "\033[0;31m", "\033[0;33m", "\033[0;37m" },
    /* THEME_AI: Royal Indigo + Soft Lavender */
    { "INDIGO PULSE",  "\033[38;5;62m",  "\033[38;5;141m", "\033[38;5;183m", "\033[0;35m", "\033[0;36m", "\033[0;37m" },
    /* THEME_FORCE: Tactical Olive-Slate + Sand Gold */
    { "TACTICAL SAND", "\033[38;5;101m", "\033[38;5;179m", "\033[38;5;222m", "\033[0;33m", "\033[0;32m", "\033[0;37m" }
};

static UITheme g_activeTheme      = THEME_MAIN;
static int     g_supports256Color = 1;

static inline void initThemeConsole(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            if (!SetConsoleMode(hOut, dwMode)) {
                g_supports256Color = 0;
            }
        } else {
            g_supports256Color = 0;
        }
    }
    SetConsoleOutputCP(65001);
#endif
}

static inline void setUITheme(UITheme theme) {
    if (theme >= THEME_MAIN && theme <= THEME_FORCE) {
        g_activeTheme = theme;
    } else {
        g_activeTheme = THEME_MAIN;
    }
}

static inline UITheme getUITheme(void) {
    return g_activeTheme;
}

static inline int _ciContains(const char *haystack, const char *needle) {
    if (!haystack || !needle || !*needle) return 0;
    size_t nLen = strlen(needle);
    for (size_t i = 0; haystack[i]; i++) {
        size_t j = 0;
        while (j < nLen && haystack[i + j] &&
               tolower((unsigned char)haystack[i + j]) == tolower((unsigned char)needle[j])) {
            j++;
        }
        if (j == nLen) return 1;
    }
    return 0;
}

static inline void setThemeByCategory(const char *category) {
    if (!category) { setUITheme(THEME_MAIN); return; }

    if (_ciContains(category, "natural") || _ciContains(category, "flood") ||
        _ciContains(category, "cyclone") || _ciContains(category, "quake") ||
        _ciContains(category, "storm")   || _ciContains(category, "hydro")) {
        setUITheme(THEME_FLOOD);
    } else if (_ciContains(category, "health")  || _ciContains(category, "dengue") ||
               _ciContains(category, "medical") || _ciContains(category, "pandemic") ||
               _ciContains(category, "virus")) {
        setUITheme(THEME_DENGUE);
    } else if (_ciContains(category, "hazard")   || _ciContains(category, "fire") ||
               _ciContains(category, "chemical") || _ciContains(category, "gas") ||
               _ciContains(category, "collapse")) {
        setUITheme(THEME_FIRE);
    } else if (_ciContains(category, "force") || _ciContains(category, "patrol") ||
               _ciContains(category, "army")) {
        setUITheme(THEME_FORCE);
    } else {
        setUITheme(THEME_MAIN);
    }
}

static inline const char* thPrimary(void) {
    return g_supports256Color ? PRO_PALETTES[g_activeTheme].primary256
                              : PRO_PALETTES[g_activeTheme].primary16;
}

static inline const char* thAccent(void) {
    return g_supports256Color ? PRO_PALETTES[g_activeTheme].accent256
                              : PRO_PALETTES[g_activeTheme].accent16;
}

static inline const char* thHighlight(void) {
    return g_supports256Color ? PRO_PALETTES[g_activeTheme].badge256
                              : PRO_PALETTES[g_activeTheme].badge16;
}

static inline const char* thName(void) {
    return PRO_PALETTES[g_activeTheme].name;
}

#endif