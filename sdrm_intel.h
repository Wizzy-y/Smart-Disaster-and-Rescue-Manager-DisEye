#ifndef SDRM_INTEL_H
#define SDRM_INTEL_H

#include "common.h"

#define INTEL_MODEL_REL "models\\qwen2.5-0.5b-instruct-q4_k_m.gguf"
#define INTEL_LLAMA_REL "llama-bin\\llama-cli.exe"
#define INTEL_MAX_OUT   65536

/* ---------------- INTERNAL HELPERS ---------------- */
static inline int intelReadInt(void) {
    int val;
    if (scanf("%d", &val) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }
    return val;
}

static inline int intelStrContainsI(const char *text, const char *query) {
    if (!text || !query || query[0] == '\0') return 1;
    for (int i = 0; text[i] != '\0'; i++) {
        int j = 0;
        while (text[i + j] != '\0' && query[j] != '\0') {
            char a = text[i + j];
            char b = query[j];
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b) break;
            j++;
        }
        if (query[j] == '\0') return 1;
    }
    return 0;
}

static int intelCountLines(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;
    char line[512];
    int count = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        int hasChar = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
                hasChar = 1;
                break;
            }
        }
        if (hasChar) count++;
    }
    fclose(fp);
    return count;
}

/* ---------------- 1. DISEYE AI (KNOWLEDGE BASE + LIVE MINI-RAG) ---------------- */
static void intelSeedKB(void) {
    FILE *check = fopen("diseye_kb.txt", "r");
    if (check != NULL) {
        fclose(check);
        return;
    }

    FILE *fp = fopen("diseye_kb.txt", "w");
    if (fp != NULL) {
        fprintf(fp,
            "SOFTWARE: Smart Disaster & Rescue Management (SDRM v4.5) built in C by DIU SWE Team (Ovi, Rodela, Fatiha).\n"
            "MODULES: Flood Management (Shelters, SOS Queue, Missing Persons, Danger Zones, Historical Infographic, Embankment/Badh Repair Tracker), "
            "Dengue Health, Fire Hazards, Dynamic Disaster Modules, BMD Weather & River Level Monitor, Donation Payment Gateway (bKash/Nagad/Rocket/Card), and Live Summary TXT Report Export.\n"
            "BANGLADESH HELPLINES: 999 (National Emergency Police/Fire/Ambulance), 1090 (Weather & Cyclone IVR), 16163 (Fire Service), 16263 (Health/Dengue), 333 (Govt Info & Relief).\n"
            "SAFETY RULES: During floods move to high shelters, turn off electricity, drink boiled/Halotab water, keep ORS and dry food. During fire stay low under smoke and call 999/16163. For dengue remove stagnant water and seek care if fever/platelets drop.\n"
        );
        fclose(fp);
    }
}

static void intelWriteLiveContext(FILE *fp, const char *question) {
    FILE *kb = fopen("diseye_kb.txt", "r");
    if (kb != NULL) {
        char buf[1500];
        size_t n = fread(buf, 1, sizeof(buf) - 1, kb);
        buf[n] = '\0';
        fprintf(fp, "%s\n", buf);
        fclose(kb);
    }

    fprintf(fp, "LIVE DATABASE SNAPSHOT:\n");

    FILE *afp = fopen("alert.txt", "r");
    if (afp != NULL) {
        char alertLine[160];
        if (fgets(alertLine, sizeof(alertLine), afp) != NULL) {
            alertLine[strcspn(alertLine, "\r\n")] = '\0';
            fprintf(fp, "- Central Alert: %s\n", alertLine);
        }
        fclose(afp);
    }

    FILE *wfp = fopen("weather_pro.txt", "r");
    if (wfp != NULL) {
        char area[40], river[30], cond[40], sig[40];
        int tc, hum, wind, rain, rcm;
        fprintf(fp, "- High-Risk Weather: ");
        int wShown = 0;
        while (fscanf(wfp, " %39[^,],%d,%d,%d,%d,%29[^,],%d,%39[^,],%39[^\n]\n",
                      area, &tc, &hum, &wind, &rain, river, &rcm, cond, sig) == 9) {
            int matchQ = intelStrContainsI(question, area) || intelStrContainsI(question, river);
            if (matchQ || rcm >= 20 || wind >= 45) {
                fprintf(fp, "%s(%dC,Rain:%dmm,%s:%+dcm,%s); ", area, tc, rain, river, rcm, sig);
                wShown++;
                if (wShown >= 6) break;
            }
        }
        fprintf(fp, "\n");
        fclose(wfp);
    }

    FILE *efp = fopen("embankments.txt", "r");
    if (efp != NULL) {
        int id, prog;
        char name[60], dist[35], river[30], cond[35], act[45], stat[25], team[40];
        fprintf(fp, "- Embankments(Badh): ");
        int eShown = 0;
        while (fscanf(efp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                      &id, name, dist, river, cond, act, &prog, stat, team) == 9) {
            int matchQ = intelStrContainsI(question, dist) || intelStrContainsI(question, name) ||
                         intelStrContainsI(question, "badh") || intelStrContainsI(question, "embankment") ||
                         intelStrContainsI(question, "dam");
            if (matchQ || prog < 50) {
                fprintf(fp, "#%d %s(%s,%s,%d%%,%s); ", id, name, dist, cond, prog, stat);
                eShown++;
                if (eShown >= 5) break;
            }
        }
        fprintf(fp, "\n");
        fclose(efp);
    }

    double raised = 0, disbursed = 0;
    int txns = 0;
    FILE *dfp = fopen("donations_pro.txt", "r");
    if (dfp != NULL) {
        char tx[32], dn[50], ac[25], mt[20], fn[50], dt[20];
        double amt;
        while (fscanf(dfp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                      tx, dn, ac, mt, fn, &amt, dt) == 7) {
            raised += amt;
            txns++;
        }
        fclose(dfp);
    }
    FILE *disfp = fopen("disbursements.txt", "r");
    if (disfp != NULL) {
        char f1[50], n1[100], d1[20];
        double a1;
        while (fscanf(disfp, " %49[^,],%99[^,],%lf,%19[^\n]\n", f1, n1, &a1, d1) == 4) {
            disbursed += a1;
        }
        fclose(disfp);
    }
    fprintf(fp, "- Relief Fund: Total Raised BDT %.0f (%d donations), Disbursed BDT %.0f, Reserve BDT %.0f.\n",
            raised, txns, disbursed, (raised - disbursed > 0 ? raised - disbursed : 0));

    fprintf(fp, "- Live Records: %d Shelters, %d SOS Cases, %d Missing Reports, %d Users.\n",
            intelCountLines("flood_shelters.txt"),
            intelCountLines("flood_sos.txt"),
            intelCountLines("flood_missing.txt"),
            intelCountLines("users.txt"));

    if (intelStrContainsI(question, "shelter") || intelStrContainsI(question, "sylhet") ||
        intelStrContainsI(question, "feni") || intelStrContainsI(question, "dhaka") ||
        intelStrContainsI(question, "sunamganj")) {
        FILE *sfp = fopen("flood_shelters.txt", "r");
        if (sfp != NULL) {
            char line[256];
            int sShown = 0;
            fprintf(fp, "- Active Shelters: ");
            while (fgets(line, sizeof(line), sfp) != NULL && sShown < 4) {
                line[strcspn(line, "\r\n")] = '\0';
                if (line[0] != '\0') {
                    fprintf(fp, "[%s] ", line);
                    sShown++;
                }
            }
            fprintf(fp, "\n");
            fclose(sfp);
        }
    }
}

static int intelCreatePrompt(const char *question, const char *prompt_file) {
    FILE *fp = fopen(prompt_file, "w");
    if (fp == NULL) {
        printf("\n%s[Error]: Unable to create DisEye prompt file.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        return 0;
    }

    fprintf(fp,
        "<|im_start|>system\n"
        "You are DisEye, the live AI assistant built inside Smart Disaster & Rescue Management (SDRM). "
        "Use the knowledge base and LIVE DATABASE SNAPSHOT below to give exact, factual answers in 2-4 crisp sentences. "
        "Do not invent numbers; cite live data when asked.\n\n"
    );
    intelWriteLiveContext(fp, question);
    fprintf(fp,
        "<|im_end|>\n"
        "<|im_start|>user\n"
        "%s\n"
        "<|im_end|>\n"
        "<|im_start|>assistant\n",
        question
    );

    fclose(fp);
    return 1;
}

static int intelRunModel(const char *llama_full, const char *model_full,
                         const char *prompt_full, const char *resp_full) {
#ifdef _WIN32
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    SECURITY_ATTRIBUTES sa;
    HANDLE output_file;
    char command[4096];
    char working_dir[1024];

    memset(&si, 0, sizeof(si));
    memset(&pi, 0, sizeof(pi));
    memset(&sa, 0, sizeof(sa));

    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    output_file = CreateFileA(
        resp_full, GENERIC_WRITE, FILE_SHARE_READ, &sa,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL
    );
    if (output_file == INVALID_HANDLE_VALUE) {
        printf("\n%s[Error]: Unable to create DisEye response file.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        return 0;
    }

    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = output_file;
    si.hStdError = output_file;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);

    snprintf(command, sizeof(command),
        "\"%s\" -m \"%s\" -f \"%s\" -c 2048 -n 220 "
        "--single-turn --no-display-prompt --no-show-timings --log-disable --simple-io --temp 0.2",
        llama_full, model_full, prompt_full
    );

    GetCurrentDirectoryA(sizeof(working_dir), working_dir);

    BOOL ok = CreateProcessA(
        llama_full, command, NULL, NULL, TRUE,
        CREATE_NO_WINDOW, NULL, working_dir, &si, &pi
    );
    CloseHandle(output_file);

    if (!ok) {
        printf("\n%s[Error]: Unable to start DisEye engine (WinErr %lu).%s\n",
               CLR_BRIGHT_RED, GetLastError(), CLR_RESET);
        return 0;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exit_code = 0;
    GetExitCodeProcess(pi.hProcess, &exit_code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    if (exit_code != 0) {
        printf("\n%s[Error]: DisEye exited with code %lu.%s\n", CLR_BRIGHT_RED, exit_code, CLR_RESET);
        return 0;
    }
    return 1;
#else
    (void)llama_full; (void)model_full; (void)prompt_full; (void)resp_full;
    printf("\n[Error]: DisEye Windows engine requires Windows.\n");
    return 0;
#endif
}

static void intelShowResponse(const char *resp_full) {
    FILE *fp = fopen(resp_full, "rb");
    if (fp == NULL) {
        printf("\n%s[Error]: Unable to read DisEye response.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        return;
    }

    char *buffer = (char *)malloc(INTEL_MAX_OUT);
    if (buffer == NULL) {
        fclose(fp);
        return;
    }

    size_t nread = fread(buffer, 1, INTEL_MAX_OUT - 1, fp);
    buffer[nread] = '\0';
    fclose(fp);

    char *start = NULL;

    char *p = buffer;
    while ((p = strstr(p, "<|im_start|>assistant")) != NULL) {
        start = p + strlen("<|im_start|>assistant");
        p = start;
    }

    if (start == NULL) {
        char *echo = strstr(buffer, "> <|im_start|>system");
        if (echo != NULL) {
            char *trunc = strstr(echo, "truncated)");
            if (trunc != NULL) start = trunc + strlen("truncated)");
        }
    }

    if (start == NULL) {
        char *glob = strstr(buffer, "/glob");
        if (glob != NULL) {
            char *nl = strchr(glob, '\n');
            if (nl != NULL) start = nl + 1;
        }
    }

    if (start != NULL) {
        memmove(buffer, start, strlen(start) + 1);
    }

    char *end;
    if ((end = strstr(buffer, "[ Prompt:")) != NULL) *end = '\0';
    if ((end = strstr(buffer, "Exiting...")) != NULL) *end = '\0';
    if ((end = strstr(buffer, "<|im_end|>")) != NULL) *end = '\0';
    if ((end = strstr(buffer, "<|endoftext|>")) != NULL) *end = '\0';

    char *clean = buffer;
    while (*clean == '\n' || *clean == '\r' || *clean == ' ' || *clean == '\t') clean++;
    size_t len = strlen(clean);
    while (len > 0 && (clean[len - 1] == '\n' || clean[len - 1] == '\r' || clean[len - 1] == ' ' || clean[len - 1] == '>')) {
        clean[--len] = '\0';
    }

    /* Strip markdown "**" for clean terminal display */
    char *src = clean, *dst = clean;
    while (*src) {
        if (src[0] == '*' && src[1] == '*') src += 2;
        else *dst++ = *src++;
    }
    *dst = '\0';

    printf("\n%sDisEye:%s %s%s%s\n",
           CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET,
           CLR_BRIGHT_WHITE, strlen(clean) > 0 ? clean : "No response generated.", CLR_RESET);
    printDivider(70);
    free(buffer);
}

static void disEyeProMenu(void) {
#ifdef _WIN32
    char model_full[1024], llama_full[1024], prompt_full[1024], resp_full[1024];
    char question[1024];

    intelSeedKB();

    if (!GetFullPathNameA(INTEL_MODEL_REL, sizeof(model_full), model_full, NULL) ||
        !GetFullPathNameA(INTEL_LLAMA_REL, sizeof(llama_full), llama_full, NULL) ||
        !GetFullPathNameA("diseye_prompt.txt", sizeof(prompt_full), prompt_full, NULL) ||
        !GetFullPathNameA("diseye_response.txt", sizeof(resp_full), resp_full, NULL)) {
        printf("\n%s[Error]: Failed to resolve DisEye paths.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    if (GetFileAttributesA(model_full) == INVALID_FILE_ATTRIBUTES) {
        printf("\n%s[Error]: Model missing at: %s%s\n", CLR_BRIGHT_RED, model_full, CLR_RESET);
        pauseScreen();
        return;
    }
    if (GetFileAttributesA(llama_full) == INVALID_FILE_ATTRIBUTES) {
        printf("\n%s[Error]: llama-cli.exe missing at: %s%s\n", CLR_BRIGHT_RED, llama_full, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    printHeaderBox("DISEYE AI ASSISTANT  [LIVE DATABASE BRAIN]",
                   "Synced with Weather, Embankments, Donations, Shelters & KB");
    printf(" %sTry asking:%s\n", CLR_BOLD CLR_BRIGHT_YELLOW, CLR_RESET);
    printf("  * \"Tell me about this software\"\n");
    printf("  * \"Which embankments are critical right now?\"\n");
    printf("  * \"How much relief donation is raised?\"\n");
    printf("  * \"What is the weather danger in Sylhet or Feni?\"\n");
    printf(" %sType 'exit' or '0' to return.%s\n", CLR_DIM, CLR_RESET);
    printDivider(70);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    while (1) {
        printf("\n%sYou:%s ", CLR_BOLD CLR_BRIGHT_CYAN, CLR_RESET);
        fflush(stdout);

        if (fgets(question, sizeof(question), stdin) == NULL) break;
        question[strcspn(question, "\r\n")] = '\0';
        if (question[0] == '\0') continue;
        if (strcmp(question, "exit") == 0 || strcmp(question, "0") == 0) break;

        printf("%s[DisEye is reading live SDRM records & thinking...]%s\n", CLR_YELLOW, CLR_RESET);
        if (intelCreatePrompt(question, prompt_full) &&
            intelRunModel(llama_full, model_full, prompt_full, resp_full)) {
            intelShowResponse(resp_full);
        }
    }
#else
    printf("\nDisEye requires Windows.\n");
    pauseScreen();
#endif
}

/* ---------------- 2. DISTRICT QUICK LOOKUP ---------------- */
static void districtQuickLookup(void) {
    clearScreen();
    printHeaderBox("DISTRICT-WIDE QUICK INTELLIGENCE LOOKUP",
                   "Weather + River Level + Embankments + Shelters in One Search");

    char distQuery[40];
    printf(" Enter District Name (e.g., Sylhet, Feni, Sunamganj, Dhaka): ");
    scanf(" %39[^\n]", distQuery);

    clearScreen();
    printHeaderBox("DISTRICT SITUATION BRIEFING", distQuery);

    printf("\n %s[1] WEATHER & RIVER TELEMETRY%s\n", CLR_BOLD CLR_BRIGHT_BLUE, CLR_RESET);
    printDivider(70);
    FILE *wfp = fopen("weather_pro.txt", "r");
    int foundW = 0;
    if (wfp != NULL) {
        char area[40], river[30], cond[40], sig[40];
        int tc, hum, wind, rain, rcm;
        while (fscanf(wfp, " %39[^,],%d,%d,%d,%d,%29[^,],%d,%39[^,],%39[^\n]\n",
                      area, &tc, &hum, &wind, &rain, river, &rcm, cond, sig) == 9) {
            if (intelStrContainsI(area, distQuery) || intelStrContainsI(river, distQuery)) {
                foundW = 1;
                printf("  * %s%s%s | Temp: %dC | Rain: %dmm | Wind: %dkm/h\n",
                       CLR_BOLD CLR_BRIGHT_WHITE, area, CLR_RESET, tc, rain, wind);
                printf("    River: %s (%s%+dcm%s) | %s | Alert: %s%s%s\n",
                       river, rcm > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN, rcm, CLR_RESET,
                       cond, CLR_BRIGHT_YELLOW, sig, CLR_RESET);
            }
        }
        fclose(wfp);
    }
    if (!foundW) printf("  No weather telemetry found for '%s'.\n", distQuery);

    printf("\n %s[2] EMBANKMENT (BADH) INFRASTRUCTURE STATUS%s\n", CLR_BOLD CLR_BRIGHT_MAGENTA, CLR_RESET);
    printDivider(70);
    FILE *efp = fopen("embankments.txt", "r");
    int foundE = 0;
    if (efp != NULL) {
        int id, prog;
        char name[60], dist[35], river[30], cond[35], act[45], stat[25], team[40];
        while (fscanf(efp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                      &id, name, dist, river, cond, act, &prog, stat, team) == 9) {
            if (intelStrContainsI(dist, distQuery) || intelStrContainsI(name, distQuery)) {
                foundE = 1;
                printf("  * #%d %s (%s) | Cond: %s%s%s | Status: [%s]\n    Progress: ",
                       id, name, river, CLR_BRIGHT_RED, cond, CLR_RESET, stat);
                printProgressBar(prog, 18, 0);
                printf(" | Team: %s\n", team);
            }
        }
        fclose(efp);
    }
    if (!foundE) printf("  No embankment records matched '%s'.\n", distQuery);

    printf("\n %s[3] MATCHING SHELTERS & SOS RECORDS%s\n", CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
    printDivider(70);
    int foundS = 0;
    FILE *sfp = fopen("flood_shelters.txt", "r");
    if (sfp != NULL) {
        char line[256];
        while (fgets(line, sizeof(line), sfp) != NULL) {
            if (intelStrContainsI(line, distQuery)) {
                line[strcspn(line, "\r\n")] = '\0';
                printf("  [Shelter] %s\n", line);
                foundS = 1;
            }
        }
        fclose(sfp);
    }
    FILE *sosfp = fopen("flood_sos.txt", "r");
    if (sosfp != NULL) {
        char line[256];
        while (fgets(line, sizeof(line), sosfp) != NULL) {
            if (intelStrContainsI(line, distQuery)) {
                line[strcspn(line, "\r\n")] = '\0';
                printf("  %s[SOS]%s %s\n", CLR_BRIGHT_RED, CLR_RESET, line);
                foundS = 1;
            }
        }
        fclose(sosfp);
    }
    if (!foundS) printf("  No matching shelter or SOS entries for '%s'.\n", distQuery);

    pauseScreen();
}

/* ---------------- 3. SYSTEM AUDIT LOG VIEWER (ADMIN) ---------------- */
static void viewAuditLogs(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Admin can view System Audit Logs!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    printHeaderBox("[ADMIN] TIMESTAMPED SYSTEM AUDIT LOGS",
                   "Security & Operations Activity Trail (audit_log.txt)");

    FILE *fp = fopen("audit_log.txt", "r");
    char ts[32], actor[50], act[120];
    int count = 0;

    if (fp != NULL) {
        while (fscanf(fp, " %31[^,],%49[^,],%119[^\n]\n", ts, actor, act) == 3) {
            count++;
            printf(" %s[%s]%s %s%-16s%s -> %s\n",
                   CLR_DIM, ts, CLR_RESET,
                   CLR_BRIGHT_CYAN, actor, CLR_RESET, act);
        }
        fclose(fp);
    }

    if (count == 0) {
        printf("\n %s[Info]: No audit events logged yet.%s\n", CLR_YELLOW, CLR_RESET);
    } else {
        printDivider(70);
        printf(" %sTotal Logged Events: %d%s\n", CLR_BOLD CLR_BRIGHT_WHITE, count, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- 4. EXECUTIVE LIVE COMMAND HUB ---------------- */
static void commandCenterMenu(int role) {
    int choice;
    do {
        clearScreen();
        int users = intelCountLines("users.txt");
        int shelters = intelCountLines("flood_shelters.txt");
        int sos = intelCountLines("flood_sos.txt");
        int missing = intelCountLines("flood_missing.txt");
        int audits = intelCountLines("audit_log.txt");

        int totalW = 0, highW = 0;
        FILE *wfp = fopen("weather_pro.txt", "r");
        if (wfp != NULL) {
            char a[40], r[30], c[40], s[40];
            int tc, hu, wi, ra, rc;
            while (fscanf(wfp, " %39[^,],%d,%d,%d,%d,%29[^,],%d,%39[^,],%39[^\n]\n",
                          a, &tc, &hu, &wi, &ra, r, &rc, c, s) == 9) {
                totalW++;
                if (rc >= 20 || wi >= 40 || ra >= 100) highW++;
            }
            fclose(wfp);
        }

        int totalE = 0, critE = 0, sumProg = 0;
        FILE *efp = fopen("embankments.txt", "r");
        if (efp != NULL) {
            int id, pr;
            char n[60], d[35], r[30], co[35], ac[45], st[25], tm[40];
            while (fscanf(efp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                          &id, n, d, r, co, ac, &pr, st, tm) == 9) {
                totalE++;
                sumProg += pr;
                if (pr < 50 || intelStrContainsI(co, "Critical")) critE++;
            }
            fclose(efp);
        }

        double raised = 0, disbursed = 0;
        FILE *dfp = fopen("donations_pro.txt", "r");
        if (dfp != NULL) {
            char tx[32], dn[50], ac[25], mt[20], fn[50], dt[20];
            double amt;
            while (fscanf(dfp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                          tx, dn, ac, mt, fn, &amt, dt) == 7) {
                raised += amt;
            }
            fclose(dfp);
        }
        FILE *disfp = fopen("disbursements.txt", "r");
        if (disfp != NULL) {
            char f1[50], n1[100], d1[20];
            double a1;
            while (fscanf(disfp, " %49[^,],%99[^,],%lf,%19[^\n]\n", f1, n1, &a1, d1) == 4) {
                disbursed += a1;
            }
            fclose(disfp);
        }

        int avgEmbankPct = (totalE > 0) ? (sumProg / totalE) : 0;
        int fundGoalPct = (int)((raised / 200000.0) * 100.0);
        if (fundGoalPct > 100) fundGoalPct = 100;

        printHeaderBox("EXECUTIVE LIVE ANALYTICS & COMMAND CENTER",
                       "Real-Time Cross-Module Telemetry  |  SDRM v4.5");

        printf(" %sRegistered Users :%s %-5d  |  %sActive Shelters :%s %-5d  |  %sSOS Cases :%s %s%d%s\n",
               CLR_DIM, CLR_RESET, users,
               CLR_DIM, CLR_RESET, shelters,
               CLR_DIM, CLR_RESET, CLR_BRIGHT_RED, sos, CLR_RESET);
        printf(" %sMissing Reports  :%s %-5d  |  %sHigh-Risk Weather:%s %s%d/%d%s   |  %sAudit Logs:%s %d\n",
               CLR_DIM, CLR_RESET, missing,
               CLR_DIM, CLR_RESET, CLR_BRIGHT_YELLOW, highW, totalW, CLR_RESET,
               CLR_DIM, CLR_RESET, audits);
        printDivider(70);

        printf(" %sEmbankments Critical:%s %s%d of %d%s  | Avg Repair : ",
               CLR_BOLD, CLR_RESET, CLR_BRIGHT_RED, critE, totalE, CLR_RESET);
        printProgressBar(avgEmbankPct, 18, 0);
        printf("\n");

        printf(" %sRelief Fund Raised  :%s %sBDT %.0f%s | Goal 200k : ",
               CLR_BOLD, CLR_RESET, CLR_BRIGHT_GREEN, raised, CLR_RESET);
        printProgressBar(fundGoalPct, 18, 0);
        printf("\n");
        printf(" %sDisbursed to Field  :%s BDT %.0f  | Reserve   : %sBDT %.0f%s\n",
               CLR_DIM, CLR_RESET, disbursed,
               CLR_BRIGHT_CYAN, (raised - disbursed > 0 ? raised - disbursed : 0), CLR_RESET);

        printDivider(70);
        printf(" %s[1]%s District Quick Lookup %s(All Modules by District)%s\n",
               CLR_BRIGHT_CYAN, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s Launch DisEye AI %s[Live Database Brain]%s\n",
               CLR_BRIGHT_MAGENTA, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET);
        if (role == 1) {
            printf(" %s[3]%s [Admin] View Timestamped System Audit Logs\n", CLR_BRIGHT_RED, CLR_RESET);
        }
        printf(" %s[0]%s Back to Dashboard\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = intelReadInt();

        if (choice == 1) districtQuickLookup();
        else if (choice == 2) disEyeProMenu();
        else if (choice == 3 && role == 1) viewAuditLogs(role);
        else if (choice != 0) {
            printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif