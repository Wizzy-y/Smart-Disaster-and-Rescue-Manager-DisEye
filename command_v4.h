#ifndef COMMAND_V4_H
#define COMMAND_V4_H

#include "common.h"
#include "dynamic_mod.h"

/* ========================================================================
   PHASE 3: UNIFIED COMMAND CENTER, GLOBAL SEARCH & v4.0 TXT REPORT
   ======================================================================== */

typedef struct {
    int floodTotal, floodActive, floodResolved, floodHigh;
    int dynModCount;
    int dynTotal, dynActive, dynResolved, dynHigh;
    int shelterCount, shelterCap, shelterOcc, shelterFull;
    int missingTotal, missingPending, missingFound;
    int callTotal, callPending, callResolved;
    int volTotal, volActive;
} SDRMGlobalStats;

/* ---------------- INTERNAL HELPERS ---------------- */
static inline int cmdCiContains(const char *haystack, const char *needle) {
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

static inline void cmdGetAlertText(char *buf, size_t sz) {
    FILE *fp = fopen("alert.txt", "r");
    if (fp != NULL && fgets(buf, (int)sz, fp) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
        fclose(fp);
        if (buf[0] != '\0') return;
    } else if (fp != NULL) {
        fclose(fp);
    }
    snprintf(buf, sz, "MONSOON WATCH: Sylhet & Feni Rivers Above Danger Level - DisEye AI Online!");
}

static inline void cmdGetNowStr(char *buf, size_t sz) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) {
        strftime(buf, sz, "%Y-%m-%d %H:%M:%S", t);
    } else {
        snprintf(buf, sz, "2026-12-04 00:00:00");
    }
}

/* ---------------- LIVE CROSS-MODULE DATA COLLECTOR ---------------- */
static inline void cmdCollectGlobalStats(SDRMGlobalStats *st) {
    memset(st, 0, sizeof(*st));

    /* 1. Flood SOS */
    FILE *fp = fopen("flood_sos.txt", "r");
    if (fp != NULL) {
        char line[350];
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strlen(line) < 5) continue;
            st->floodTotal++;
            if (cmdCiContains(line, ",Resolved")) {
                st->floodResolved++;
            } else {
                st->floodActive++;
                if (cmdCiContains(line, ",High,")) st->floodHigh++;
            }
        }
        fclose(fp);
    }

    /* 2. Flood Shelters */
    fp = fopen("flood_shelters.txt", "r");
    if (fp != NULL) {
        int id, cap, occ;
        char n[60], loc[80], ph[25], status[20];
        while (fscanf(fp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                      &id, n, loc, ph, &cap, &occ, status) == 7) {
            st->shelterCount++;
            st->shelterCap += cap;
            st->shelterOcc += occ;
            if (strcmp(status, "Full") == 0 || (cap > 0 && (occ * 100) / cap >= 95)) {
                st->shelterFull++;
            }
        }
        fclose(fp);
    }

    /* 3. Missing Persons */
    fp = fopen("flood_missing.txt", "r");
    if (fp != NULL) {
        char line[400];
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strlen(line) < 5) continue;
            st->missingTotal++;
            if (cmdCiContains(line, ",Found") || cmdCiContains(line, ",Verified") ||
                cmdCiContains(line, ",Closed")) {
                st->missingFound++;
            } else {
                st->missingPending++;
            }
        }
        fclose(fp);
    }

    /* 4. Call Center */
    fp = fopen("call_center.txt", "r");
    if (fp != NULL) {
        char line[300];
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strlen(line) < 5) continue;
            st->callTotal++;
            if (cmdCiContains(line, ",Resolved")) st->callResolved++;
            else st->callPending++;
        }
        fclose(fp);
    }

    /* 5. Volunteers */
    fp = fopen("volunteer_apps.txt", "r");
    if (fp != NULL) {
        char line[350];
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strlen(line) < 5) continue;
            st->volTotal++;
            if (cmdCiContains(line, "In Progress")) st->volActive++;
        }
        fclose(fp);
    }

    /* 6. All Phase 2 Dynamic Modules */
    char names[20][50], types[20][40];
    st->dynModCount = dynLoadModules(names, types, 20);
    for (int i = 0; i < st->dynModCount; i++) {
        char caseFile[64], zoneFile[64];
        dynBuildFiles(names[i], caseFile, sizeof(caseFile), zoneFile, sizeof(zoneFile));

        int t = 0, a = 0, r = 0, h = 0;
        dynGetModuleStats(caseFile, &t, &a, &r, &h);
        st->dynTotal    += t;
        st->dynActive   += a;
        st->dynResolved += r;
        st->dynHigh     += h;
    }
}

/* ---------------- VIEW 1: LIVE UNIFIED ANALYTICS ---------------- */
static inline void cmdShowLiveAnalytics(void) {
    clearScreen();
    SDRMGlobalStats st;
    cmdCollectGlobalStats(&st);

    printHeaderBox("SDRM v4.0 LIVE COMMAND ANALYTICS",
                   "Real-Time Cross-Module Operational Telemetry");

    int allTotal    = st.floodTotal + st.dynTotal;
    int allActive   = st.floodActive + st.dynActive;
    int allResolved = st.floodResolved + st.dynResolved;
    int allHigh     = st.floodHigh + st.dynHigh;
    int resPct      = (allTotal > 0) ? (allResolved * 100) / allTotal : 100;
    int shPct       = (st.shelterCap > 0) ? (st.shelterOcc * 100) / st.shelterCap : 0;

    printf(" %s-- OVERALL DISPATCH HEALTH --%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf("   Total Incidents : %s%-4d%s | Active: %s%-4d%s | High Risk: %s%-3d%s\n",
           CLR_BRIGHT_WHITE, allTotal, CLR_RESET,
           (allActive > 0 ? CLR_TH_ACCENT : CLR_BRIGHT_GREEN), allActive, CLR_RESET,
           (allHigh > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), allHigh, CLR_RESET);
    printf("   Resolution Rate : ");
    printProgressBar(resPct, 28, 0);
    printf("\n");
    printf("   Shelter Load    : ");
    printProgressBar(shPct, 28, 1);
    printf(" %s(%d/%d)%s\n", CLR_DIM, st.shelterOcc, st.shelterCap, CLR_RESET);

    printDivider(70);
    printf(" %s-- CORE & SUPPORT MODULES --%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf("   %-24s Total: %-3d | Active: %-3d | High: %s%-3d%s\n",
           "Flood SOS Queue", st.floodTotal, st.floodActive,
           (st.floodHigh > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), st.floodHigh, CLR_RESET);
    printf("   %-24s Total: %-3d | Full  : %-3d | Load: %d%%\n",
           "Flood Shelters", st.shelterCount, st.shelterFull, shPct);
    printf("   %-24s Total: %-3d | Open  : %-3d | Found: %d\n",
           "Missing Persons", st.missingTotal, st.missingPending, st.missingFound);
    printf("   %-24s Total: %-3d | Open  : %-3d | Done : %d\n",
           "Call Center Desk", st.callTotal, st.callPending, st.callResolved);
    printf("   %-24s Total: %-3d | Active Missions: %d\n",
           "Volunteer Roster", st.volTotal, st.volActive);

    printDivider(70);
    printf(" %s-- DYNAMIC MODULES TELEMETRY (%d Active) --%s\n",
           CLR_TH_ACCENT, st.dynModCount, CLR_RESET);

    char names[20][50], types[20][40];
    int dCount = dynLoadModules(names, types, 20);
    if (dCount == 0) {
        printf("   %s[Info]: No dynamic modules installed.%s\n", CLR_DIM, CLR_RESET);
    } else {
        for (int i = 0; i < dCount; i++) {
            char cf[64], zf[64];
            dynBuildFiles(names[i], cf, sizeof(cf), zf, sizeof(zf));
            int t = 0, a = 0, r = 0, h = 0;
            dynGetModuleStats(cf, &t, &a, &r, &h);
            int mpct = (t > 0) ? (r * 100) / t : 100;
            printf("   %s%-20s%s Tot:%-2d Act:%-2d Hi:%s%-2d%s ",
                   CLR_BRIGHT_WHITE, names[i], CLR_RESET,
                   t, a, (h > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), h, CLR_RESET);
            printProgressBar(mpct, 12, 0);
            printf("\n");
        }
    }

    printDivider(70);
    pauseScreen();
}

/* ---------------- VIEW 2: CRITICAL HIGH-RISK RADAR ---------------- */
static inline void cmdCriticalRadar(void) {
    clearScreen();
    printHeaderBox("CRITICAL HIGH-RISK THREAT RADAR",
                   "Unresolved HIGH-Priority Incidents Across All Modules");

    int found = 0;

    /* Flood High-Risk Active Cases */
    FILE *fp = fopen("flood_sos.txt", "r");
    if (fp != NULL) {
        int id, ppl;
        char name[50], loc[60], etype[40], det[120], prio[15], unit[50], stat[25];
        while (fscanf(fp, "%d,%49[^,],%59[^,],%39[^,],%d,%119[^,],%14[^,],%49[^,],%24[^\n]\n",
                      &id, name, loc, etype, &ppl, det, prio, unit, stat) == 9) {
            if (strcmp(prio, "High") == 0 && strcmp(stat, "Resolved") != 0) {
                found++;
                printf(" %s[FLOOD #%d]%s %s%s%s (%d ppl) - %s | %s[%s]%s\n",
                       CLR_BRIGHT_RED, id, CLR_RESET,
                       CLR_BRIGHT_WHITE, name, CLR_RESET, ppl, loc,
                       CLR_TH_ACCENT, stat, CLR_RESET);
                printf("   %sIssue:%s %s | %sUnit:%s %s\n",
                       CLR_DIM, CLR_RESET, det, CLR_DIM, CLR_RESET, unit);
                printDivider(70);
            }
        }
        fclose(fp);
    }

    /* Dynamic Modules High-Risk Active Cases */
    char names[20][50], types[20][40];
    int dCount = dynLoadModules(names, types, 20);
    for (int i = 0; i < dCount; i++) {
        char cf[64], zf[64];
        dynBuildFiles(names[i], cf, sizeof(cf), zf, sizeof(zf));
        FILE *dfp = fopen(cf, "r");
        if (dfp == NULL) continue;

        struct DynIncident inc;
        while (fscanf(dfp, "%d,%49[^,],%59[^,],%14[^,],%119[^,],%49[^,],%19[^,],%23[^\n]\n",
                      &inc.id, inc.reporter, inc.location, inc.priority,
                      inc.details, inc.unit, inc.status, inc.timestamp) == 8) {
            if (strcmp(inc.priority, "High") == 0 && strcmp(inc.status, "Resolved") != 0) {
                found++;
                printf(" %s[%s #%d]%s %s%s%s - %s | %s[%s]%s\n",
                       CLR_BRIGHT_RED, names[i], inc.id, CLR_RESET,
                       CLR_BRIGHT_WHITE, inc.reporter, CLR_RESET, inc.location,
                       CLR_TH_ACCENT, inc.status, CLR_RESET);
                printf("   %sIssue:%s %s | %sUnit:%s %s\n",
                       CLR_DIM, CLR_RESET, inc.details, CLR_DIM, CLR_RESET, inc.unit);
                printDivider(70);
            }
        }
        fclose(dfp);
    }

    if (found == 0) {
        printf("\n %s[ALL CLEAR]: Zero unresolved HIGH-risk incidents across monitored queues!%s\n",
               CLR_BRIGHT_GREEN, CLR_RESET);
    } else {
        printf(" %sTotal Critical Active Alerts:%s %s%d%s\n",
               CLR_DIM, CLR_RESET, CLR_BRIGHT_RED, found, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- VIEW 3: PURE-C LIVE SUMMARY TXT REPORT ---------------- */
void exportSummaryReportV4(void) {
    clearScreen();
    printHeaderBox("EXPORTING SDRM v4.5 LIVE SUMMARY REPORT",
                   "Generating Structured Text Report (sdrm_v4_report.txt)");

    SDRMGlobalStats st;
    cmdCollectGlobalStats(&st);

    char alertMsg[180], nowStr[40];
    cmdGetAlertText(alertMsg, sizeof(alertMsg));
    cmdGetNowStr(nowStr, sizeof(nowStr));

    int allTotal    = st.floodTotal + st.dynTotal;
    int allActive   = st.floodActive + st.dynActive;
    int allResolved = st.floodResolved + st.dynResolved;
    int allHigh     = st.floodHigh + st.dynHigh;
    int resPct      = (allTotal > 0) ? (allResolved * 100) / allTotal : 100;
    int shPct       = (st.shelterCap > 0) ? (st.shelterOcc * 100) / st.shelterCap : 0;

    FILE *txt = fopen("sdrm_v4_report.txt", "w");
    if (txt == NULL) {
        printf("\n %s[Error]: Could not create sdrm_v4_report.txt!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    fprintf(txt, "========================================================================\n");
    fprintf(txt, "     SMART DISASTER & RESCUE MANAGEMENT (SDRM v4.5) - LIVE REPORT\n");
    fprintf(txt, "     Generated : %s\n", nowStr);
    fprintf(txt, "========================================================================\n");
    fprintf(txt, "[CENTRAL ALERT]: %s\n\n", alertMsg);

    fprintf(txt, "--- OVERALL COMMAND SUMMARY ---\n");
    fprintf(txt, "Total Incidents  : %d | Active : %d | High Risk : %d | Resolution : %d%%\n",
            allTotal, allActive, allHigh, resPct);
    fprintf(txt, "Shelter Load     : %d / %d (%d%%) | Full Shelters : %d | Dynamic Modules : %d\n",
            st.shelterOcc, st.shelterCap, shPct, st.shelterFull, st.dynModCount);
    fprintf(txt, "Missing Open     : %d | Call Center Open : %d | Active Volunteers : %d\n\n",
            st.missingPending, st.callPending, st.volActive);

    fprintf(txt, "--- ACTIVE DISASTER MODULES BREAKDOWN ---\n");
    fprintf(txt, "%-22s | %-18s | Total | Active | High | Res%%\n", "Module", "Category");
    fprintf(txt, "------------------------------------------------------------------------\n");

    int fPct = (st.floodTotal > 0) ? (st.floodResolved * 100) / st.floodTotal : 100;
    fprintf(txt, "%-22s | %-18s | %5d | %6d | %4d | %3d%%\n",
            "Flood Management", "Natural", st.floodTotal, st.floodActive, st.floodHigh, fPct);

    char names[20][50], types[20][40];
    int dCount = dynLoadModules(names, types, 20);
    for (int i = 0; i < dCount; i++) {
        char cf[64], zf[64];
        dynBuildFiles(names[i], cf, sizeof(cf), zf, sizeof(zf));
        int t = 0, a = 0, r = 0, h = 0;
        dynGetModuleStats(cf, &t, &a, &r, &h);
        int mpct = (t > 0) ? (r * 100) / t : 100;
        fprintf(txt, "%-22s | %-18s | %5d | %6d | %4d | %3d%%\n",
                names[i], types[i], t, a, h, mpct);
    }

    fprintf(txt, "\n--- FLOOD SHELTER LIVE OCCUPANCY ---\n");
    FILE *sfp = fopen("flood_shelters.txt", "r");
    if (sfp != NULL) {
        int id, cap, occ;
        char n[60], loc[80], ph[25], status[20];
        while (fscanf(sfp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                      &id, n, loc, ph, &cap, &occ, status) == 7) {
            int p = (cap > 0) ? (occ * 100) / cap : 0;
            fprintf(txt, "#%-2d %-26s | %-20s | %4d/%-4d (%3d%%) | %s\n",
                    id, n, loc, occ, cap, (p > 100 ? 100 : p), status);
        }
        fclose(sfp);
    }

    fprintf(txt, "\n--- RECENT SYSTEM AUDIT ACTIVITY (LAST 8 EVENTS) ---\n");
    FILE *afp = fopen("audit_log.txt", "r");
    if (afp != NULL) {
        char lines[200][200];
        int ac = 0;
        while (ac < 200 && fgets(lines[ac], sizeof(lines[ac]), afp) != NULL) {
            lines[ac][strcspn(lines[ac], "\r\n")] = '\0';
            if (lines[ac][0] != '\0') ac++;
        }
        fclose(afp);

        int start = (ac > 8) ? ac - 8 : 0;
        for (int i = ac - 1; i >= start; i--) {
            char *c1 = strchr(lines[i], ',');
            if (!c1) continue;
            *c1 = '\0';
            char *c2 = strchr(c1 + 1, ',');
            if (!c2) continue;
            *c2 = '\0';
            fprintf(txt, "[%s] %-16s : %s\n", lines[i], c1 + 1, c2 + 1);
        }
    }

    fprintf(txt, "========================================================================\n");
    fclose(txt);
    logAuditEvent("System", "Exported SDRM v4.5 Summary Report (TXT)");

    printf("\n %s[Success]: Live report saved to 'sdrm_v4_report.txt'!%s\n",
           CLR_BRIGHT_GREEN, CLR_RESET);
    printf(" %sOpening report file...%s\n", CLR_DIM, CLR_RESET);

#ifdef _WIN32
    system("start \"\" \"sdrm_v4_report.txt\"");
#endif
    pauseScreen();
}

/* ---------------- PHASE 3 MAIN MENU ---------------- */
void commandCenterV4Menu(int role) {
    (void)role;
    int choice;
    do {
        setUITheme(THEME_MAIN);
        clearScreen();
        printHeaderBox("COMMAND CENTER: ANALYTICS, RADAR & TXT REPORT",
                       "Phase 3 Unified Intelligence  |  Core + Dynamic Modules");

        printf(" %s[1]%s %sLive Cross-Module Analytics & Resolution Telemetry%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf(" %s[2]%s %sCritical High-Risk Threat Radar%s %s(Urgent Unresolved Cases)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sExport Live Command Summary Report%s %s[TXT FILE]%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET);
        printf("\n %s[0]%s %sBack to Central Dashboard%s\n",
               CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = dynReadInt();

        if (choice == 1) cmdShowLiveAnalytics();
        else if (choice == 2) cmdCriticalRadar();
        else if (choice == 3) exportSummaryReportV4();
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif