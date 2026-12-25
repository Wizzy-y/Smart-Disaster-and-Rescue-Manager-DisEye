#ifndef DISEYE_V4_H
#define DISEYE_V4_H

#include "common.h"
#include "dynamic_mod.h"
#include "command_v4.h"

/* ========================================================================
  DISEYE AI LIVE BRAIN ENGINE (SDRM v4.0)
   ======================================================================== */

static inline void ai4ReadLine(char *buf, size_t sz) {
    if (fgets(buf, (int)sz, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

/* Exact whole-word case-insensitive matcher (prevents 'hi' matching 'this') */
static inline int ai4HasWord(const char *text, const char *word) {
    if (!text || !word || !*word) return 0;
    size_t wLen = strlen(word);
    for (size_t i = 0; text[i]; i++) {
        if (i > 0 && isalnum((unsigned char)text[i - 1])) continue;
        size_t j = 0;
        while (j < wLen && text[i + j] &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)word[j])) {
            j++;
        }
        if (j == wLen && !isalnum((unsigned char)text[i + j])) {
            return 1;
        }
    }
    return 0;
}

/* ---------------- DEAD MAN'S SWITCH (AUTO-SOS TRIGGER) ---------------- */
static inline void ai4DeadMansSwitch(const char *triggerMsg, const char *location, int seconds) {
    if (seconds < 3) seconds = 10;

    char cleanLoc[60], cleanDet[120];
    snprintf(cleanLoc, sizeof(cleanLoc), "%s",
             (location && location[0] != '\0') ? location : "Auto-Ping GPS / Last Known Area");
    snprintf(cleanDet, sizeof(cleanDet), "DEAD MAN SWITCH AUTO-SOS (Trigger: %s)",
             (triggerMsg && triggerMsg[0] != '\0') ? triggerMsg : "Manual Arming");
    dynSanitize(cleanLoc);
    dynSanitize(cleanDet);

    setUITheme(THEME_FIRE);
    clearScreen();
    printHeaderBox("!!! DEAD MAN'S SWITCH ACTIVATED — AUTO-SOS ARMED !!!",
                   "No Response = Automatic CRITICAL Rescue Dispatch to SDRM Queue");

    printf(" %sLocation :%s %s%s%s\n", CLR_DIM, CLR_RESET, CLR_BRIGHT_WHITE, cleanLoc, CLR_RESET);
    printf(" %sTrigger  :%s %s%s%s\n", CLR_DIM, CLR_RESET, CLR_TH_ACCENT, cleanDet, CLR_RESET);
    printDivider(70);
    printf(" %sControls :%s Press %s[C]%s or %s[ESC]%s to CANCEL  |  Press %s[ENTER]%s to SEND NOW\n\n",
           CLR_DIM, CLR_RESET,
           CLR_BRIGHT_GREEN, CLR_RESET,
           CLR_BRIGHT_GREEN, CLR_RESET,
           CLR_BRIGHT_RED, CLR_RESET);

    int cancelled = 0;
    int forceNow  = 0;

#ifdef _WIN32
    while (_kbhit()) _getch();

    for (int sec = seconds; sec > 0 && !cancelled && !forceNow; sec--) {
        int pct = ((seconds - sec) * 100) / seconds;
        printf("\r %s[COUNTDOWN]%s Auto-firing CRITICAL SOS in %s%2d sec%s  ",
               CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_WHITE, sec, CLR_RESET);
        printProgressBar(pct, 20, 1);
        fflush(stdout);

        Beep((sec <= 3) ? 1100 : 800, 110);

        for (int step = 0; step < 10; step++) {
            if (_kbhit()) {
                int ch = _getch();
                if (ch == 'c' || ch == 'C' || ch == 27) {
                    cancelled = 1;
                    break;
                } else if (ch == 13) {
                    forceNow = 1;
                    break;
                }
            }
            Sleep(90);
        }
    }
#else
    printf(" %s[COUNTDOWN]%s Auto-firing CRITICAL SOS in %d seconds...\n",
           CLR_BRIGHT_RED, CLR_RESET, seconds);
    fflush(stdout);
#endif

    printf("\n\n");
    printDivider(70);

    if (cancelled) {
        printf(" %s[SAFE — CANCELLED]: Dead Man's Switch disarmed by user. No SOS sent.%s\n",
               CLR_BRIGHT_GREEN, CLR_RESET);
        logAuditEvent("DisEye DeadManSwitch", "Armed and Safely Disarmed by User");
    } else {
        int lastId = 0;
        FILE *rfp = fopen("flood_sos.txt", "r");
        if (rfp != NULL) {
            char line[400];
            while (fgets(line, sizeof(line), rfp) != NULL) {
                int idVal = 0;
                if (sscanf(line, "%d,", &idVal) == 1 && idVal > lastId) {
                    lastId = idVal;
                }
            }
            fclose(rfp);
        }
        int newId = lastId + 1;

        FILE *wfp = fopen("flood_sos.txt", "a");
        if (wfp != NULL) {
            fprintf(wfp, "%d,AUTO-SOS (Dead Man Switch),%s,Emergency Distress / Trapped,1,%s,High,Unassigned,Pending\n",
                    newId, cleanLoc, cleanDet);
            fclose(wfp);
        }
        logAuditEvent("DisEye DeadManSwitch", "Auto-Dispatched CRITICAL Priority-1 SOS");

#ifdef _WIN32
        Beep(1300, 220);
        Beep(1300, 220);
#endif
        printf(" %s[SOS DISPATCHED — PRIORITY 1 HIGH]%s\n", CLR_BRIGHT_RED, CLR_RESET);
        printf("   Case ID   : %s#%d%s (Logged Live to SDRM Rescue Queue & Critical Radar)\n",
               CLR_BRIGHT_WHITE, newId, CLR_RESET);
        printf("   Location  : %s\n", cleanLoc);
        printf("   Emergency : Dial %s999%s / %s16163%s / SDRM Hotline %s+253-35-077%s if able.\n",
               CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET,
               CLR_BRIGHT_WHITE, CLR_RESET);
    }

    printDivider(70);
    pauseScreen();
    setUITheme(THEME_AI);
}

static inline void ai4ManualDeadManMenu(void) {
    clearScreen();
    printHeaderBox("DISEYE AI: DEAD MAN'S SWITCH (MANUAL ARMING)",
                   "Set Location & Timer — Auto-Dispatches SOS If You Don't Cancel");

    char loc[60];
    printf(" Enter Your Current Location / Area (or press Enter for Auto-GPS): ");
    ai4ReadLine(loc, sizeof(loc));

    printf(" Enter Countdown Timer in Seconds (e.g. 10 for quick demo | 0 to cancel): ");
    int sec = dynReadInt();
    if (sec <= 0) return;
    if (sec > 120) sec = 120;

    ai4DeadMansSwitch("Manual Safety Timer Expired", loc, sec);
}

/* ---------------- INTERACTIVE "ASK DISEYE AI" CHAT ---------------- */
static inline int ai4ReplyFromDynamicModules(const char *q) {
    char names[20][50], types[20][40];
    int dCount = dynLoadModules(names, types, 20);
    int matched = 0;

    for (int i = 0; i < dCount; i++) {
        if (cmdCiContains(q, names[i])) {
            matched = 1;
            char cf[64], zf[64];
            dynBuildFiles(names[i], cf, sizeof(cf), zf, sizeof(zf));
            int t = 0, a = 0, r = 0, h = 0;
            dynGetModuleStats(cf, &t, &a, &r, &h);

            printf(" %s[Live Module: %s]%s Category: %s\n", CLR_TH_ACCENT, names[i], CLR_RESET, types[i]);
            printf("   Live Queue -> Total: %d | Active: %d | High Risk: %d | Resolved: %d\n", t, a, h, r);

            FILE *pfp = fopen("dynamic_parts.txt", "r");
            if (pfp != NULL) {
                char line[300];
                int shown = 0;
                while (shown < 3 && fgets(line, sizeof(line), pfp) != NULL) {
                    line[strcspn(line, "\r\n")] = '\0';
                    char *c1 = strchr(line, ',');
                    if (!c1) continue;
                    *c1 = '\0';
                    char *c2 = strchr(c1 + 1, ',');
                    if (!c2) continue;
                    *c2 = '\0';
                    if (dynStrCaseEq(line, names[i])) {
                        printf("   %s-> %s:%s %s\n", CLR_TH_PRIMARY, c1 + 1, CLR_RESET, c2 + 1);
                        shown++;
                    }
                }
                fclose(pfp);
            }
        }
    }
    return matched;
}

static inline int ai4ReplyFromShelters(const char *q) {
    int askShelter = cmdCiContains(q, "shelter") || cmdCiContains(q, "camp") ||
                     cmdCiContains(q, "safe zone") || cmdCiContains(q, "ashroy");
    FILE *fp = fopen("flood_shelters.txt", "r");
    if (fp == NULL) return 0;

    int id, cap, occ, shown = 0;
    char n[60], loc[80], ph[25], status[20];
    while (fscanf(fp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                  &id, n, loc, ph, &cap, &occ, status) == 7) {
        int locHit = 0;
        char tempLoc[80];
        snprintf(tempLoc, sizeof(tempLoc), "%s", loc);
        char *tok = strtok(tempLoc, " ,-");
        while (tok != NULL) {
            if (strlen(tok) >= 4 && ai4HasWord(q, tok)) {
                locHit = 1;
                break;
            }
            tok = strtok(NULL, " ,-");
        }

        if (locHit || (askShelter && strcmp(status, "Full") != 0)) {
            if (shown == 0) {
                printf(" %s[Live Shelter Match]%s\n", CLR_TH_ACCENT, CLR_RESET);
            }
            int freeSp = cap - occ;
            if (freeSp < 0) freeSp = 0;
            printf("   %s#%d%s %s (%s) | Free: %s%d%s/%d | Phone: %s [%s]\n",
                   CLR_TH_PRIMARY, id, CLR_RESET, n, loc,
                   (freeSp > 50 ? CLR_BRIGHT_GREEN : CLR_TH_ACCENT), freeSp, CLR_RESET,
                   cap, ph, status);
            shown++;
        }
    }
    fclose(fp);
    return shown > 0;
}

static inline int ai4AnswerQuery(const char *q) {
    /* 0. DEAD MAN'S SWITCH DISTRESS DETECTOR (Whole-word safe) */
    int askingInfo = cmdCiContains(q, "about") || cmdCiContains(q, "what is") ||
                     cmdCiContains(q, "how does") || cmdCiContains(q, "explain");
    int isDistress = !askingInfo &&
                     (ai4HasWord(q, "help")    ||
                      cmdCiContains(q, "bachao")  ||
                      cmdCiContains(q, "save me") ||
                      ai4HasWord(q, "trapped") ||
                      ai4HasWord(q, "mayday")  ||
                      ai4HasWord(q, "stuck"));

    if (isDistress) {
        ai4DeadMansSwitch(q, "Auto-Ping GPS / DisEye Chat Distress", 10);
        return 1;
    }

    int answered = 0;
    printf("\n %sDisEye AI >%s\n", CLR_BOLD, CLR_RESET);

    /* ---------- COMMON CONVERSATIONAL & SOFTWARE QUESTIONS ---------- */

    /* 1. Greetings */
    if (ai4HasWord(q, "hi") || ai4HasWord(q, "hello") || ai4HasWord(q, "hey") ||
        cmdCiContains(q, "salam") || cmdCiContains(q, "kemon") || cmdCiContains(q, "good morning") ||
        cmdCiContains(q, "good evening")) {
        printf(" %s[Greeting]%s Hello! I am %sDisEye AI v4.0%s, your live disaster response assistant.\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf("   Ask me about this software, live shelters, active SOS status, survival protocols, or type 'help' for Auto-SOS.\n");
        answered = 1;
    }

    /* 2. About Software / SDRM / Features */
    if (cmdCiContains(q, "software") || cmdCiContains(q, "sdrm") || cmdCiContains(q, "project") ||
        cmdCiContains(q, "about this") || cmdCiContains(q, "system") || cmdCiContains(q, "feature") ||
        cmdCiContains(q, "what can you do") || cmdCiContains(q, "how to use") || cmdCiContains(q, "about")) {
        printf(" %s[About SDRM v4.0]%s Smart Disaster & Rescue Manager (SDRM v4.0) is a modular C-based\n",
               CLR_TH_ACCENT, CLR_RESET);
        printf("   Bangladesh emergency command platform built for full disaster lifecycle operations:\n");
        printf("   %s*%s Core Modules    : Flood (Pre/During/Post + Badh), Dengue Health, Fire Rescue\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s Dynamic Engine  : Admin can deploy unlimited new disaster/pandemic modules live\n", CLR_TH_PRIMARY, CLR_RESET);
printf("   %s*%s Command Center  : Cross-module live analytics, threat radar & TXT summary report\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s DisEye AI v4.0  : Live DB intelligence chat, survival protocols & Dead Man's Switch\n", CLR_TH_PRIMARY, CLR_RESET);
        answered = 1;
    }

    /* 3. Who are you / About DisEye AI */
    if (cmdCiContains(q, "who are you") || cmdCiContains(q, "what are you") ||
        cmdCiContains(q, "your name") || cmdCiContains(q, "diseye") || ai4HasWord(q, "ai")) {
        printf(" %s[Identity]%s I am %sDisEye AI%s — the integrated Live Database Brain inside SDRM v4.0.\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf("   I scan live SOS queues, shelters, missing records, and dynamic modules in real time to guide citizens & rescuers.\n");
        answered = 1;
    }

    /* 4. Developers / Team / Credits */
    if (cmdCiContains(q, "who made") || cmdCiContains(q, "developer") || cmdCiContains(q, "creator") ||
        cmdCiContains(q, "team") || cmdCiContains(q, "author") || cmdCiContains(q, "built") ||
        ai4HasWord(q, "diu") || ai4HasWord(q, "ovi") || ai4HasWord(q, "rodela") || ai4HasWord(q, "fatiha")) {
        printf(" %s[Development Team]%s Built by Software Engineering (SWE) students at %sDaffodil International University (DIU)%s:\n",
               CLR_TH_ACCENT, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf("   %s*%s Faisal As-Sami Ovi (Core Architecture, Flood Module, Dynamic Engine, Command Center & DisEye AI)\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s Rodela (Fire Hazard & Rescue Module)  |  Fatiha (Dengue & Medical Module)\n", CLR_TH_PRIMARY, CLR_RESET);
        answered = 1;
    }

    /* 5. Login / Roles / Security / Demo Accounts */
    if (cmdCiContains(q, "login") || cmdCiContains(q, "account") || cmdCiContains(q, "register") ||
        cmdCiContains(q, "password") || cmdCiContains(q, "role") || ai4HasWord(q, "admin") ||
        ai4HasWord(q, "demo")) {
        printf(" %s[Access & Security]%s SDRM uses MD5 password hashing & 3-tier Role-Based Access (Admin / Volunteer / Citizen).\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Demo Logins -> %sadmin / admin@123%s | %scitizen / user@123%s | %svolunteer / vol@123%s\n",
               CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        answered = 1;
    }

    /* 6. Dead Man's Switch Explanation */
    if (cmdCiContains(q, "dead man") || cmdCiContains(q, "switch") || cmdCiContains(q, "countdown") ||
        cmdCiContains(q, "auto sos")) {
        printf(" %s[Dead Man's Switch]%s Type 'help', 'bachao', or 'trapped' (or choose Option [2]) to arm a countdown.\n",
               CLR_BRIGHT_RED, CLR_RESET);
        printf("   If you don't press [C]/ESC before 0s, DisEye automatically logs a CRITICAL Priority-1 SOS to the Rescue Queue!\n");
        answered = 1;
    }

    /* 7. Donation / Relief */
    if (cmdCiContains(q, "donat") || cmdCiContains(q, "bkash") || cmdCiContains(q, "nagad") ||
        cmdCiContains(q, "rocket") || cmdCiContains(q, "fund") || cmdCiContains(q, "relief")) {
        printf(" %s[Relief Donation]%s Use Option [7] on the Landing Page or Dashboard to donate via bKash, Nagad, Rocket, or Card.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Every contribution generates a verified receipt & tracks directly toward disaster relief operations.\n");
        answered = 1;
    }

    /* 8. Volunteer Info (with Live Count) */
    if (cmdCiContains(q, "volunteer") || cmdCiContains(q, "join") || cmdCiContains(q, "mission")) {
        SDRMGlobalStats st;
        cmdCollectGlobalStats(&st);
        printf(" %s[Volunteer Hub]%s Currently %s%d registered volunteer(s)%s (%d on active mission).\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, st.volTotal, CLR_RESET, st.volActive);
        printf("   Citizens can apply from the Volunteer Command Hub or Flood Pre-Disaster menu.\n");
        answered = 1;
    }

    /* 9. Missing Persons (with Live Count) */
    if (cmdCiContains(q, "missing") || cmdCiContains(q, "lost") || cmdCiContains(q, "harano")) {
        SDRMGlobalStats st;
        cmdCollectGlobalStats(&st);
        printf(" %s[Missing Registry]%s Live Records -> Total: %d | Open Searches: %s%d%s | Found/Closed: %s%d%s.\n",
               CLR_TH_PRIMARY, CLR_RESET, st.missingTotal,
               (st.missingPending > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), st.missingPending, CLR_RESET,
               CLR_BRIGHT_GREEN, st.missingFound, CLR_RESET);
        printf("   File or update sightings under Flood Module -> [3] Post-Disaster Registry.\n");
        answered = 1;
    }

    /* 10. Live TXT Summary Report / Analytics */
    if (cmdCiContains(q, "txt") || cmdCiContains(q, "report") || cmdCiContains(q, "dashboard") ||
        cmdCiContains(q, "export") || cmdCiContains(q, "analytics")) {
        printf(" %s[Live Summary Report]%s Select [9] on the Landing Page or [3] in Command Center to export 'sdrm_v4_report.txt'.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   It generates and opens a structured live report with KPIs, shelters, dynamic modules & recent audit logs.\n");
        answered = 1;
    }

    /* 11. Weather & Rivers */
    if (cmdCiContains(q, "weather") || cmdCiContains(q, "rain") || cmdCiContains(q, "forecast") || ai4HasWord(q, "bmd")) {
        printf(" %s[Weather & Rivers]%s Open Option [5] (Weather Updates & River Danger Levels) for live rainfall & river status.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   For official Bangladesh Meteorological Dept (BMD) IVR updates, dial %s1090%s.\n", CLR_BRIGHT_WHITE, CLR_RESET);
        answered = 1;
    }

    /* 12. Current Date & Time */
    if (ai4HasWord(q, "time") || ai4HasWord(q, "date") || ai4HasWord(q, "today") || cmdCiContains(q, "somoy")) {
        char nowBuf[40];
        cmdGetNowStr(nowBuf, sizeof(nowBuf));
        printf(" %s[System Clock]%s Current SDRM Command Time: %s%s%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, nowBuf, CLR_RESET);
        answered = 1;
    }

    /* 13. Thanks / Feedback */
    if (cmdCiContains(q, "thank") || cmdCiContains(q, "dhonnobad") || cmdCiContains(q, "good job") ||
        cmdCiContains(q, "awesome") || cmdCiContains(q, "nice") || cmdCiContains(q, "great")) {
        printf(" %s[DisEye AI]%s Always ready to serve! Stay safe and let me know if you need live data or emergency guidance.\n",
               CLR_BRIGHT_GREEN, CLR_RESET);
        answered = 1;
    }

    /* ---------- LIVE DATABASE & DYNAMIC MODULE QUERIES ---------- */

    /* A. Dynamic Module Live Match */
    if (ai4ReplyFromDynamicModules(q)) answered = 1;

    /* B. Shelter & District Match */
    if (ai4ReplyFromShelters(q)) answered = 1;

    /* C. Live Telemetry / Status / High Risk */
    if (cmdCiContains(q, "status") || cmdCiContains(q, "summary") ||
        cmdCiContains(q, "report") || cmdCiContains(q, "high risk") ||
        ai4HasWord(q, "risk")      || ai4HasWord(q, "active")  ||
        cmdCiContains(q, "alert")  || ai4HasWord(q, "sos")) {
        SDRMGlobalStats st;
        cmdCollectGlobalStats(&st);
        char alertMsg[180];
        cmdGetAlertText(alertMsg, sizeof(alertMsg));

        printf(" %s[Live Telemetry]%s Active Cases: %d (High Risk: %s%d%s) | Missing Open: %d | Calls Open: %d\n",
               CLR_TH_ACCENT, CLR_RESET,
               st.floodActive + st.dynActive,
               ((st.floodHigh + st.dynHigh) > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN),
               st.floodHigh + st.dynHigh, CLR_RESET,
               st.missingPending, st.callPending);
        printf("   Central Alert: %s\n", alertMsg);
        answered = 1;
    }

    /* ---------- BUILT-IN EMERGENCY SURVIVAL KNOWLEDGE BASE ---------- */
    if (cmdCiContains(q, "flood") || cmdCiContains(q, "bonna") || cmdCiContains(q, "water") || cmdCiContains(q, "river")) {
        printf(" %s[Flood Protocol]%s Move to higher ground immediately. Avoid walking/driving through moving water.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Turn off main electricity before water enters. Boil drinking water or use purification tablets + ORS.\n");
        answered = 1;
    }
    if (cmdCiContains(q, "dengue") || cmdCiContains(q, "fever") || cmdCiContains(q, "platelet") || cmdCiContains(q, "mosquito")) {
        printf(" %s[Dengue Protocol]%s Take Paracetamol ONLY for fever — strictly avoid Aspirin/NSAIDs (Ibuprofen/Naproxen).\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Drink ORS/coconut water/fluids. Seek immediate ER care if vomiting, abdominal pain, or bleeding occurs (Call 16263).\n");
        answered = 1;
    }
    if (cmdCiContains(q, "fire") || cmdCiContains(q, "agun") || cmdCiContains(q, "smoke") || cmdCiContains(q, "burn") || cmdCiContains(q, "gas")) {
        printf(" %s[Fire & Gas Protocol]%s Stay low under smoke, cover nose with wet cloth, use STAIRS (never elevators).\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   For minor burns: run cool water 15-20 mins (no ice/toothpaste). Dial Fire Service 16163 / 999.\n");
        answered = 1;
    }
    if (cmdCiContains(q, "earthquake") || cmdCiContains(q, "vumikompo") || cmdCiContains(q, "quake")) {
        printf(" %s[Earthquake Protocol]%s DROP, COVER under sturdy desk/table, HOLD ON until shaking stops.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Stay away from glass/windows. After shaking, evacuate calmly via stairs and watch for aftershocks.\n");
        answered = 1;
    }
    if (cmdCiContains(q, "cyclone") || cmdCiContains(q, "storm") || cmdCiContains(q, "ghurnijhor")) {
        printf(" %s[Cyclone Protocol]%s Track BMD 1090 signal updates. Keep dry food, flashlight, power bank & IDs sealed in waterproof bag.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        printf("   Move to nearest cyclone shelter BEFORE landfall — never step out during the calm 'eye' of the storm.\n");
        answered = 1;
    }
    if (cmdCiContains(q, "helpline") || cmdCiContains(q, "number") || cmdCiContains(q, "call") || cmdCiContains(q, "phone") || cmdCiContains(q, "999")) {
        printf(" %s[Emergency Helplines]%s National 999 | Fire 16163 | Health/Dengue 16263 | Weather 1090 | Relief 333 | SDRM +253-35-077\n",
               CLR_TH_PRIMARY, CLR_RESET);
        answered = 1;
    }
    if (cmdCiContains(q, "kit") || cmdCiContains(q, "bag") || cmdCiContains(q, "pack") || cmdCiContains(q, "food")) {
        printf(" %s[72-Hour Go-Bag]%s 3L water/person/day, chira/gur/dry biscuits, ORS, torch + batteries, whistle, first-aid, NID copy, cash.\n",
               CLR_TH_PRIMARY, CLR_RESET);
        answered = 1;
    }

    if (!answered) {
        printf(" %s[DisEye Hint]%s I didn't find an exact match for '%s'. Try asking:\n",
               CLR_DIM, CLR_RESET, q);
        printf("   %s*%s General    : 'about software', 'who are you', 'team', 'login', 'volunteer', 'donation'\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s Live Data  : 'status', 'high risk', 'sylhet shelter', 'feni', 'missing'\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s Protocols  : 'flood', 'dengue', 'fire', 'earthquake', 'cyclone', 'kit', 'helpline'\n", CLR_TH_PRIMARY, CLR_RESET);
        printf("   %s*%s Distress   : Type 'help' / 'bachao' / 'trapped' to arm Dead Man's Switch!\n", CLR_BRIGHT_RED, CLR_RESET);
    }
    printf("\n");
    return 0;
}

static inline void ai4InteractiveChat(void) {
    int needHeader = 1;
    char query[140];

    while (1) {
        if (needHeader) {
            clearScreen();
            printHeaderBox("ASK DISEYE AI — LIVE DATABASE BRAIN",
                           "Ask about SDRM, Live Data, Survival Guides, or 'help' for Auto-SOS");
            printf(" %sExamples:%s 'about software' | 'help' (Auto-SOS) | 'status' | 'sylhet shelter' | 'exit'\n",
                   CLR_DIM, CLR_RESET);
            printDivider(70);
            needHeader = 0;
        }

        printf(" %sYou >%s ", CLR_TH_PRIMARY, CLR_RESET);
        ai4ReadLine(query, sizeof(query));

        if (query[0] == '\0') continue;
        if (dynStrCaseEq(query, "exit") || dynStrCaseEq(query, "quit") || strcmp(query, "0") == 0) {
            break;
        }

        if (ai4AnswerQuery(query)) {
            needHeader = 1;
        } else {
            printDivider(70);
        }
    }
}

/* ---------------- ADMIN / VOLUNTEER: MANAGE DEAD MAN'S SWITCH SOS ---------------- */
static inline void ai4ManageDeadManSOS(int role) {
    if (role != 1 && role != 3) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin or Volunteer can assign/update Auto-SOS alerts.%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int actionChoice;
    do {
        setUITheme(THEME_FIRE);
        clearScreen();
        printHeaderBox("DEAD MAN'S SWITCH — AUTO-SOS DISPATCH & MANAGEMENT",
                       "Assign Rescue Units & Update Status for Critical Auto-SOS Alerts");

        struct FloodSOS list[100];
        int count = 0;
        FILE *fp = fopen("flood_sos.txt", "r");
        if (fp != NULL) {
            while (count < 100 &&
                   fscanf(fp, "%d,%49[^,],%59[^,],%39[^,],%d,%119[^,],%14[^,],%49[^,],%24[^\r\n]\n",
                          &list[count].id, list[count].name, list[count].location,
                          list[count].emergencyType, &list[count].affectedPeople,
                          list[count].details, list[count].priority,
                          list[count].assignedVolunteer, list[count].status) == 9) {
                count++;
            }
            fclose(fp);
        }

        int dmsCount = 0;
        for (int i = 0; i < count; i++) {
            if (strstr(list[i].name, "AUTO-SOS") != NULL ||
                strstr(list[i].details, "DEAD MAN SWITCH") != NULL) {
                const char *sClr = (strcmp(list[i].status, "Pending") == 0) ? CLR_BRIGHT_RED :
                                   (strcmp(list[i].status, "Resolved") == 0 ? CLR_BRIGHT_GREEN : CLR_BRIGHT_YELLOW);
                printf(" %sCase #%d%s | Priority: %s[%s]%s | Status: %s[%s]%s\n",
                       CLR_TH_PRIMARY, list[i].id, CLR_RESET,
                       CLR_BOLD CLR_BRIGHT_RED, list[i].priority, CLR_RESET,
                       sClr, list[i].status, CLR_RESET);
                printf("   Location : %s%s%s | Assigned: %s%s%s\n",
                       CLR_BRIGHT_WHITE, list[i].location, CLR_RESET,
                       CLR_TH_ACCENT, list[i].assignedVolunteer, CLR_RESET);
                printf("   Trigger  : %s\n", list[i].details);
                printDivider(70);
                dmsCount++;
            }
        }

        if (dmsCount == 0) {
            printf("\n %s[Info]: No Dead Man's Switch Auto-SOS alerts found in queue.%s\n",
                   CLR_YELLOW, CLR_RESET);
            pauseScreen();
            setUITheme(THEME_AI);
            return;
        }

        printf(" %s[1]%s Assign Rescue Volunteer / Team to Auto-SOS\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[2]%s Update Auto-SOS Status (Pending / Assigned / In Progress / Resolved)\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[0]%s Back\n Enter choice: ", CLR_DIM, CLR_RESET);
        actionChoice = dynReadInt();

        if (actionChoice == 1 || actionChoice == 2) {
            printf(" Enter Auto-SOS Case ID #: ");
            int targetId = dynReadInt();
            int found = 0, updated = 0;

            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId &&
                    (strstr(list[i].name, "AUTO-SOS") != NULL ||
                     strstr(list[i].details, "DEAD MAN SWITCH") != NULL)) {
                    found = 1;
                    if (actionChoice == 1) {
                        printf(" Enter Volunteer / Rescue Unit Name: ");
                        scanf(" %49[^\n]", list[i].assignedVolunteer);
                        oviClearBuf();
                        oviSanitize(list[i].assignedVolunteer);
                        if (strcmp(list[i].status, "Pending") == 0) {
                            strcpy(list[i].status, "Assigned");
                        }
                        updated = 1;
                    } else {
                        printf(" Select Status (1. Pending | 2. Assigned | 3. In Progress | 4. Resolved): ");
                        int s = dynReadInt();
                        if (s == 1) { strcpy(list[i].status, "Pending"); updated = 1; }
                        else if (s == 2) { strcpy(list[i].status, "Assigned"); updated = 1; }
                        else if (s == 3) { strcpy(list[i].status, "In Progress"); updated = 1; }
                        else if (s == 4) { strcpy(list[i].status, "Resolved"); updated = 1; }
                        else printf("\n %s[Error]: Invalid status option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    }
                    break;
                }
            }

            if (updated) {
                oviSaveSOS(list, count);
                logAuditEvent(role == 1 ? "Admin" : "Volunteer",
                              "Assigned/Updated Dead Man's Switch Auto-SOS Case");
                printf("\n %s[Success]: Auto-SOS Case #%d updated & synced to Flood SOS Queue!%s\n",
                       CLR_BRIGHT_GREEN, targetId, CLR_RESET);
            } else if (!found) {
                printf("\n %s[Error]: Auto-SOS Case ID #%d not found!%s\n",
                       CLR_BRIGHT_RED, targetId, CLR_RESET);
            }
            pauseScreen();
        }
    } while (actionChoice != 0);

    setUITheme(THEME_AI);
}

/* ---------------- PHASE 4 MAIN MENU (ROLE-AWARE) ---------------- */
void disEyeV4MenuWithRole(int role) {
    int choice;
    do {
        setUITheme(THEME_AI);
        clearScreen();
        printHeaderBox("DISEYE AI ASSISTANT — LIVE DATABASE BRAIN v4.0",
                       "Live Database Q&A, Survival Protocols & Dead Man's Switch");

        printf(" %s[1]%s %sAsk DisEye AI%s %s(Live Chat + 'help' Dead Man's Switch)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sDead Man's Switch%s %s[AUTO-SOS COUNTDOWN]%s\n",
               CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET);
        if (role == 1 || role == 3) {
            printf(" %s[3]%s %sManage & Assign Auto-SOS Alerts%s %s[ADMIN / VOLUNTEER DISPATCH]%s\n",
                   CLR_BRIGHT_GREEN, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_YELLOW, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = dynReadInt();

        if (choice == 1) ai4InteractiveChat();
        else if (choice == 2) ai4ManualDeadManMenu();
        else if (choice == 3 && (role == 1 || role == 3)) ai4ManageDeadManSOS(role);
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);

    setUITheme(THEME_MAIN);
}

void disEyeV4Menu(void) {
    disEyeV4MenuWithRole(0);
}

#endif