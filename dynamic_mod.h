#ifndef DYNAMIC_MOD_H
#define DYNAMIC_MOD_H

#include "common.h"
#include <ctype.h>

struct DynIncident {
    int id;
    char reporter[50], location[60], priority[15], details[120], unit[50], status[20], timestamp[24];
};

struct DynSafeZone {
    int id, maxCap, occupancy;
    char name[60], location[60], contact[25], status[20];
};

/* ---------------- SHARED HELPERS ---------------- */
static inline void dynSanitize(char *s) {
    if (!s) return;
    for (int i = 0; s[i]; i++)
        if (s[i] == ',' || s[i] == '\r' || s[i] == '\n') s[i] = ' ';
}

static inline int dynReadInt(void) {
    int val, c;
    if (scanf("%d", &val) != 1) val = -1;
    while ((c = getchar()) != '\n' && c != EOF);
    return val;
}

static inline void dynReadLine(char *buf, size_t sz) {
    if (fgets(buf, (int)sz, stdin) != NULL) {
        if (!strchr(buf, '\n')) { int c; while ((c = getchar()) != '\n' && c != EOF); }
        buf[strcspn(buf, "\r\n")] = '\0';
    } else buf[0] = '\0';
}

static inline int dynStrCaseEq(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return (*a == '\0' && *b == '\0');
}

static inline int dynPriorityRank(const char *p) {
    return (strcmp(p, "High") == 0) ? 1 : (strcmp(p, "Medium") == 0 ? 2 : 3);
}

static inline void dynZoneStatus(struct DynSafeZone *z) {
    int pct = (z->maxCap > 0) ? (z->occupancy * 100) / z->maxCap : 0;
    strcpy(z->status, (pct >= 95) ? "Full" : (pct >= 70 ? "Limited" : "Available"));
}

static inline void dynMakeSlug(const char *mod, char *slug, size_t maxLen) {
    size_t j = 0;
    for (size_t i = 0; mod[i] && j + 1 < maxLen; i++) {
        unsigned char ch = (unsigned char)mod[i];
        if (isalnum(ch)) slug[j++] = (char)tolower(ch);
        else if (j > 0 && slug[j - 1] != '_') slug[j++] = '_';
    }
    while (j > 0 && slug[j - 1] == '_') j--;
    if (j == 0) snprintf(slug, maxLen, "custom_mod");
    else slug[j] = '\0';
}

static inline void dynGetTimestamp(char *buf, size_t sz) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t) strftime(buf, sz, "%Y-%m-%d %H:%M", t);
    else snprintf(buf, sz, "2026-12-04 00:00");
}

static inline void dynBuildFiles(const char *mod, char *cf, size_t cSz, char *zf, size_t zSz) {
    char slug[36];
    dynMakeSlug(mod, slug, sizeof(slug));
    snprintf(cf, cSz, "dyn_%s_cases.txt", slug);
    snprintf(zf, zSz, "dyn_%s_zones.txt", slug);
}

static inline int dynPickCategory(char *outType, size_t sz) {
    printf("\n Category: [1] Health/Pandemic | [2] Natural/Weather | [3] Fire/Hazard | [4] Force | [5] Custom\n Choice (1-5): ");
    int tc = dynReadInt();
    if (tc == 1) snprintf(outType, sz, "Health / Biological Pandemic");
    else if (tc == 2) snprintf(outType, sz, "Natural / Weather Disaster");
    else if (tc == 3) snprintf(outType, sz, "Man-Made / Structural Hazard");
    else if (tc == 4) snprintf(outType, sz, "Tactical / Joint Force Ops");
    else {
        printf(" Custom Category: ");
        dynReadLine(outType, sz); dynSanitize(outType);
        if (!outType[0]) snprintf(outType, sz, "General Emergency");
    }
    return tc;
}

/* ---------------- MODULE LIST I/O & SEEDING ---------------- */
static inline int dynLoadModules(char names[][50], char types[][40], int maxCount) {
    FILE *fp = fopen("dynamic_modules.txt", "r");
    if (!fp) return 0;
    char line[256];
    int count = 0;
    while (count < maxCount && fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        char *c = strchr(line, ',');
        if (!c) continue;
        *c = '\0';
        char *n = line, *t = c + 1;
        while (*n == ' ') n++;
        while (*t == ' ') t++;
        if (!n[0] || !t[0]) continue;
        snprintf(names[count], 50, "%s", n);
        snprintf(types[count], 40, "%s", t);
        count++;
    }
    fclose(fp);
    return count;
}

static inline void dynSaveModules(char names[][50], char types[][40], int count) {
    FILE *fp = fopen("dynamic_modules.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) fprintf(fp, "%s,%s\n", names[i], types[i]);
    fclose(fp);
}

static inline void dynSeedDefaults(const char *mod, int tc) {
    FILE *afp = fopen("dynamic_parts.txt", "a");
    if (afp) {
        if (tc == 1) fprintf(afp, "%s,Isolation & Care,Isolate suspected cases wear mask and call DGHS 16263.\n", mod);
        else if (tc == 2) fprintf(afp, "%s,Evacuation Plan,Track BMD 1090 alerts pack dry food and move to safe zone.\n", mod);
        else if (tc == 3) fprintf(afp, "%s,Hazard Evacuation,Use stairs shut off gas/power and call Fire Service 16163.\n", mod);
        else fprintf(afp, "%s,Emergency Protocol,Move to safe ground and submit SOS with exact location.\n", mod);
        fclose(afp);
    }
    char cf[64], zf[64];
    dynBuildFiles(mod, cf, sizeof(cf), zf, sizeof(zf));
    FILE *chk = fopen(zf, "r");
    if (chk) { fclose(chk); return; }
    FILE *zfp = fopen(zf, "w");
    if (zfp) {
        fprintf(zfp, "1,%s Primary Safe Hub,District Control Center,999,300,35,Available\n", mod);
        fclose(zfp);
    }
}

void addDynamicModule(void) {
    int ch;
    do {
        clearScreen();
        printHeaderBox("[ADMIN] DYNAMIC MODULE ENGINE MANAGER", "Create or Remove Scalable Disaster Modules");
        char names[20][50], types[20][40];
        int count = dynLoadModules(names, types, 20);
        for (int i = 0; i < count; i++)
            printf("  %s%d.%s %-26s %s[%s]%s\n", CLR_TH_PRIMARY, i + 1, CLR_RESET, names[i], CLR_DIM, types[i], CLR_RESET);
        if (count == 0) printf(" %s[Info]: No dynamic modules added yet.%s\n", CLR_DIM, CLR_RESET);

        printDivider(70);
        printf(" %s[1]%s + Create New Module   %s[2]%s Remove Module   %s[0]%s Back\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        ch = dynReadInt();

        if (ch == 1 && count < 20) {
            char newMod[50], modType[40];
            printf(" Module Name (0 to cancel): ");
            dynReadLine(newMod, sizeof(newMod)); dynSanitize(newMod);
            if (!newMod[0] || strcmp(newMod, "0") == 0) continue;
            int dup = 0;
            for (int i = 0; i < count; i++) if (dynStrCaseEq(names[i], newMod)) dup = 1;
            if (dup) { printf(" %s[Error]: Already exists!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }
            int tc = dynPickCategory(modType, sizeof(modType));
            snprintf(names[count], 50, "%s", newMod);
            snprintf(types[count], 40, "%s", modType);
            dynSaveModules(names, types, count + 1);
            dynSeedDefaults(newMod, tc);
            printf("\n %s[Success]: '%s' deployed live!%s\n", CLR_BRIGHT_GREEN, newMod, CLR_RESET);
            pauseScreen();
        } else if (ch == 2 && count > 0) {
            printf(" Module number to remove (1-%d, 0 cancel): ", count);
            int idx = dynReadInt();
            if (idx >= 1 && idx <= count) {
                for (int i = idx - 1; i < count - 1; i++) { strcpy(names[i], names[i + 1]); strcpy(types[i], types[i + 1]); }
                dynSaveModules(names, types, count - 1);
                printf("\n %s[Success]: Module removed!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
                pauseScreen();
            }
        }
    } while (ch != 0);
}

/* ---------------- SUB-SYSTEM 1: INCIDENT QUEUE ---------------- */
static inline void dynSaveIncidents(const char *cf, struct DynIncident list[], int n) {
    FILE *fp = fopen(cf, "w");
    if (!fp) return;
    for (int i = 0; i < n; i++)
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%s,%s\n", list[i].id, list[i].reporter, list[i].location,
                list[i].priority, list[i].details, list[i].unit, list[i].status, list[i].timestamp);
    fclose(fp);
}

static inline void dynSubmitIncident(const char *mod, const char *cf) {
    clearScreen();
    struct DynIncident inc, t;
    int lastId = 0;
    FILE *fp = fopen(cf, "r");
    if (fp) {
        while (fscanf(fp, "%d,%49[^,],%59[^,],%14[^,],%119[^,],%49[^,],%19[^,],%23[^\n]\n",
                      &t.id, t.reporter, t.location, t.priority, t.details, t.unit, t.status, t.timestamp) == 8)
            if (t.id > lastId) lastId = t.id;
        fclose(fp);
    }
    inc.id = lastId + 1;
    printHeaderBox(mod, "Submit Live Incident / SOS Report");
    printf(" Reporter Name : "); dynReadLine(inc.reporter, sizeof(inc.reporter)); dynSanitize(inc.reporter);
    if (!inc.reporter[0]) strcpy(inc.reporter, "Anonymous");
    printf(" Location      : "); dynReadLine(inc.location, sizeof(inc.location)); dynSanitize(inc.location);
    if (!inc.location[0]) strcpy(inc.location, "Unspecified");
    printf(" Details       : "); dynReadLine(inc.details, sizeof(inc.details)); dynSanitize(inc.details);
    if (!inc.details[0]) strcpy(inc.details, "Emergency help needed");
    printf(" Priority (1. High | 2. Medium | 3. Low): ");
    int p = dynReadInt();
    strcpy(inc.priority, (p == 1) ? "High" : (p == 2 ? "Medium" : "Low"));
    strcpy(inc.unit, "Unassigned");
    strcpy(inc.status, "Pending");
    dynGetTimestamp(inc.timestamp, sizeof(inc.timestamp));
    fp = fopen(cf, "a");
    if (fp) {
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%s,%s\n", inc.id, inc.reporter, inc.location,
                inc.priority, inc.details, inc.unit, inc.status, inc.timestamp);
        fclose(fp);
        logAuditEvent(inc.reporter, "Submitted Dynamic Module SOS");
        printf("\n %s[Success]: Incident #%d logged!%s\n", CLR_BRIGHT_GREEN, inc.id, CLR_RESET);
    }
    pauseScreen();
}

static inline void dynViewManageIncidents(const char *mod, const char *cf, int role) {
    int act = 0;
    do {
        clearScreen();
        printHeaderBox(mod, "Live Incident Priority Queue");
        struct DynIncident list[100];
        int n = 0;
        FILE *fp = fopen(cf, "r");
        if (fp) {
            while (n < 100 && fscanf(fp, "%d,%49[^,],%59[^,],%14[^,],%119[^,],%49[^,],%19[^,],%23[^\n]\n",
                   &list[n].id, list[n].reporter, list[n].location, list[n].priority,
                   list[n].details, list[n].unit, list[n].status, list[n].timestamp) == 8) n++;
            fclose(fp);
        }
        if (n == 0) { printf(" %s[Info]: No incidents logged yet.%s\n", CLR_DIM, CLR_RESET); pauseScreen(); return; }

        for (int i = 0; i < n - 1; i++)
            for (int j = 0; j < n - i - 1; j++) {
                int r1 = (strcmp(list[j].status, "Resolved") == 0 ? 10 : 0) + dynPriorityRank(list[j].priority);
                int r2 = (strcmp(list[j + 1].status, "Resolved") == 0 ? 10 : 0) + dynPriorityRank(list[j + 1].priority);
                if (r1 > r2) { struct DynIncident tmp = list[j]; list[j] = list[j + 1]; list[j + 1] = tmp; }
            }

        for (int i = 0; i < n; i++) {
            const char *pClr = (strcmp(list[i].priority, "High") == 0) ? CLR_BRIGHT_RED : CLR_TH_ACCENT;
            printf(" %s#%d%s %s[%s]%s [%s] %s (%s) | Unit: %s\n   -> %s\n",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET, pClr, list[i].priority, CLR_RESET,
                   list[i].status, list[i].reporter, list[i].location, list[i].unit, list[i].details);
            printDivider(70);
        }
        if (role != 1 && role != 3) { pauseScreen(); return; }

        printf(" [1] Assign Unit  [2] Update Status%s  [0] Back\n Choice: ", (role == 1) ? "  [3] Delete Case" : "");
        act = dynReadInt();
        if (act >= 1 && act <= (role == 1 ? 3 : 2)) {
            printf(" Case ID #: ");
            int tid = dynReadInt(), idx = -1;
            for (int i = 0; i < n; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) { printf(" %sNot found!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }
            if (act == 1) {
                printf(" Unit Name: "); dynReadLine(list[idx].unit, sizeof(list[idx].unit)); dynSanitize(list[idx].unit);
                if (strcmp(list[idx].status, "Pending") == 0) strcpy(list[idx].status, "Dispatched");
            } else if (act == 2) {
                printf(" Status (1.Pending 2.Dispatched 3.Resolved): ");
                int s = dynReadInt();
                if (s == 1) strcpy(list[idx].status, "Pending");
                else if (s == 2) strcpy(list[idx].status, "Dispatched");
                else if (s == 3) strcpy(list[idx].status, "Resolved");
            } else if (act == 3 && role == 1) {
                for (int i = idx; i < n - 1; i++) list[i] = list[i + 1];
                n--;
            }
            dynSaveIncidents(cf, list, n);
            logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Managed Dynamic Case");
            printf(" %s[Success]: Updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            pauseScreen();
        }
    } while (act != 0);
}

/* ---------------- SUB-SYSTEM 2: SAFE ZONES (ADMIN CRUD) ---------------- */
static inline void dynSaveZones(const char *zf, struct DynSafeZone list[], int n) {
    FILE *fp = fopen(zf, "w");
    if (!fp) return;
    for (int i = 0; i < n; i++)
        fprintf(fp, "%d,%s,%s,%s,%d,%d,%s\n", list[i].id, list[i].name, list[i].location,
                list[i].contact, list[i].maxCap, list[i].occupancy, list[i].status);
    fclose(fp);
}

static inline void dynSafeZonesMenu(const char *mod, const char *zf, int role) {
    int ch = 0;
    do {
        clearScreen();
        printHeaderBox(mod, "Safe Zones, Shelters & Relief Points");
        struct DynSafeZone list[50];
        int n = 0;
        FILE *fp = fopen(zf, "r");
        if (fp) {
            while (n < 50 && fscanf(fp, "%d,%59[^,],%59[^,],%24[^,],%d,%d,%19[^\n]\n",
                   &list[n].id, list[n].name, list[n].location, list[n].contact,
                   &list[n].maxCap, &list[n].occupancy, list[n].status) == 7) n++;
            fclose(fp);
        }
        for (int i = 0; i < n; i++) {
            int pct = (list[i].maxCap > 0) ? (list[i].occupancy * 100) / list[i].maxCap : 0;
            printf(" %s#%d%s %-30s [%s] | %s (%s)\n    Load: %d/%d ",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET, list[i].name, list[i].status,
                   list[i].location, list[i].contact, list[i].occupancy, list[i].maxCap);
            printProgressBar(pct, 16, 1); printf("\n");
        }
        if (n == 0) printf(" %s[Info]: No safe zones yet.%s\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        if (role != 1 && role != 3) { pauseScreen(); return; }

        printf(" [1] Update Load%s  [0] Back\n Choice: ", (role == 1) ? "  [2] +Add  [3] Edit  [4] Delete" : "");
        ch = dynReadInt();
        if (ch == 2 && role == 1 && n < 50) {
            struct DynSafeZone nz;
            int maxId = 0; for (int i = 0; i < n; i++) if (list[i].id > maxId) maxId = list[i].id;
            nz.id = maxId + 1;
            printf(" Name: "); dynReadLine(nz.name, sizeof(nz.name)); dynSanitize(nz.name);
            if (!nz.name[0]) continue;
            printf(" Location: "); dynReadLine(nz.location, sizeof(nz.location)); dynSanitize(nz.location);
            printf(" Contact: "); dynReadLine(nz.contact, sizeof(nz.contact)); dynSanitize(nz.contact);
            printf(" Max Capacity: "); nz.maxCap = dynReadInt(); if (nz.maxCap <= 0) nz.maxCap = 100;
            printf(" Current Count: "); nz.occupancy = dynReadInt(); if (nz.occupancy < 0) nz.occupancy = 0;
            dynZoneStatus(&nz);
            list[n++] = nz;
            dynSaveZones(zf, list, n);
            printf(" %s[Success]: Safe Zone added!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
        } else if ((ch == 1 || (role == 1 && (ch == 3 || ch == 4))) && n > 0) {
            printf(" Zone ID #: ");
            int tid = dynReadInt(), idx = -1;
            for (int i = 0; i < n; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) { printf(" %sNot found!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }
            if (ch == 1) {
                printf(" New Occupancy: "); list[idx].occupancy = dynReadInt();
                if (list[idx].occupancy < 0) list[idx].occupancy = 0;
                dynZoneStatus(&list[idx]);
            } else if (ch == 3) {
                char b[60];
                printf(" [Enter = keep]\n Name [%s]: ", list[idx].name); dynReadLine(b, sizeof(b));
                if (b[0]) { dynSanitize(b); snprintf(list[idx].name, 60, "%s", b); }
                printf(" Location [%s]: ", list[idx].location); dynReadLine(b, sizeof(b));
                if (b[0]) { dynSanitize(b); snprintf(list[idx].location, 60, "%s", b); }
                printf(" Contact [%s]: ", list[idx].contact); dynReadLine(b, sizeof(b));
                if (b[0]) { dynSanitize(b); snprintf(list[idx].contact, 25, "%s", b); }
                printf(" Max Cap [%d]: ", list[idx].maxCap); dynReadLine(b, sizeof(b));
                if (b[0] && atoi(b) > 0) list[idx].maxCap = atoi(b);
                dynZoneStatus(&list[idx]);
            } else if (ch == 4) {
                for (int i = idx; i < n - 1; i++) list[i] = list[i + 1];
                n--;
            }
            dynSaveZones(zf, list, n);
            printf(" %s[Success]: Updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
        }
    } while (ch != 0);
}

/* ---------------- SUB-SYSTEM 3: PROTOCOLS (ADMIN CRUD) ---------------- */
static inline void dynProtocolsMenu(const char *mod, int role) {
    int ch = 0;
    do {
        clearScreen();
        printHeaderBox(mod, "Emergency Protocols & Safety Guidelines");
        char all[300][300], titles[20][60], details[20][150];
        int matchIdx[20], total = 0, n = 0;
        FILE *fp = fopen("dynamic_parts.txt", "r");
        if (fp) {
            char line[300];
            while (total < 300 && fgets(line, sizeof(line), fp)) {
                line[strcspn(line, "\r\n")] = '\0';
                if (!line[0]) continue;
                snprintf(all[total], 300, "%s", line);
                char tmp[300]; snprintf(tmp, sizeof(tmp), "%s", line);
                char *c1 = strchr(tmp, ',');
                if (c1) {
                    *c1 = '\0';
                    char *c2 = strchr(c1 + 1, ',');
                    if (c2 && n < 20 && dynStrCaseEq(tmp, mod)) {
                        *c2 = '\0';
                        snprintf(titles[n], 60, "%s", c1 + 1);
                        snprintf(details[n], 150, "%s", c2 + 1);
                        matchIdx[n] = total;
                        printf(" %s[%d]%s %s\n", CLR_TH_PRIMARY, n + 1, CLR_RESET, titles[n]);
                        n++;
                    }
                }
                total++;
            }
            fclose(fp);
        }
        if (n == 0) printf(" %s[Info]: No protocols yet.%s\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        int optAdd = n + 1, optEdit = n + 2, optDel = n + 3;
        if (role == 1) {
            printf(" [%d] +Add", optAdd);
            if (n > 0) printf("  [%d] Edit  [%d] Delete", optEdit, optDel);
            printf("  ");
        }
        printf("[0] Back\n Choice: ");
        ch = dynReadInt();

        if (ch >= 1 && ch <= n) {
            clearScreen(); printHeaderBox(titles[ch - 1], mod);
            printf("\n %s%s%s\n", CLR_WHITE, details[ch - 1], CLR_RESET); pauseScreen();
        } else if (role == 1 && ch == optAdd) {
            char t[60], d[150];
            printf(" Title: "); dynReadLine(t, sizeof(t)); dynSanitize(t);
            if (!t[0]) continue;
            printf(" Details: "); dynReadLine(d, sizeof(d)); dynSanitize(d);
            FILE *afp = fopen("dynamic_parts.txt", "a");
            if (afp) { fprintf(afp, "%s,%s,%s\n", mod, t, d[0] ? d : "Follow safety steps."); fclose(afp); }
            printf(" %s[Success]: Added!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
        } else if (role == 1 && n > 0 && (ch == optEdit || ch == optDel)) {
            printf(" Guideline # (1-%d): ", n);
            int num = dynReadInt();
            if (num < 1 || num > n) continue;
            if (ch == optEdit) {
                char nt[60], nd[150], b[150];
                snprintf(nt, 60, "%s", titles[num - 1]); snprintf(nd, 150, "%s", details[num - 1]);
                printf(" Title [%s]: ", nt); dynReadLine(b, sizeof(b));
                if (b[0]) { dynSanitize(b); snprintf(nt, 60, "%s", b); }
                printf(" Details [%s]: ", nd); dynReadLine(b, sizeof(b));
                if (b[0]) { dynSanitize(b); snprintf(nd, 150, "%s", b); }
                snprintf(all[matchIdx[num - 1]], 300, "%s,%s,%s", mod, nt, nd);
            } else {
                for (int i = matchIdx[num - 1]; i < total - 1; i++) strcpy(all[i], all[i + 1]);
                total--;
            }
            FILE *wfp = fopen("dynamic_parts.txt", "w");
            if (wfp) { for (int i = 0; i < total; i++) fprintf(wfp, "%s\n", all[i]); fclose(wfp); }
            printf(" %s[Success]: Updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
        }
    } while (ch != 0);
}

/* ---------------- STATS & MAIN ENTRY ---------------- */
static inline void dynGetModuleStats(const char *cf, int *total, int *active, int *resolved, int *highActive) {
    *total = *active = *resolved = *highActive = 0;
    FILE *fp = fopen(cf, "r");
    if (!fp) return;
    struct DynIncident t;
    while (fscanf(fp, "%d,%49[^,],%59[^,],%14[^,],%119[^,],%49[^,],%19[^,],%23[^\n]\n",
                  &t.id, t.reporter, t.location, t.priority, t.details, t.unit, t.status, t.timestamp) == 8) {
        (*total)++;
        if (strcmp(t.status, "Resolved") == 0) (*resolved)++;
        else { (*active)++; if (strcmp(t.priority, "High") == 0) (*highActive)++; }
    }
    fclose(fp);
}

void openDynamicModule(char modName[], char modType[], int role) {
    char cf[64], zf[64], curType[40];
    snprintf(curType, sizeof(curType), "%s", modType);
    dynBuildFiles(modName, cf, sizeof(cf), zf, sizeof(zf));

    int subChoice;
    do {
        setThemeByCategory(curType);
        clearScreen();
        char titleBuf[80];
        snprintf(titleBuf, sizeof(titleBuf), "%s MANAGEMENT MODULE", modName);
        printHeaderBox(titleBuf, curType);

        int t = 0, a = 0, r = 0, h = 0;
        dynGetModuleStats(cf, &t, &a, &r, &h);
        printf(" Live: Total:%d | Active:%d | High:%d | Resolved: ", t, a, h);
        printProgressBar((t > 0) ? (r * 100) / t : 100, 14, 0);
        printf("\n"); printDivider(70);

        printf(" %s[1]%s Submit Incident / SOS\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[2]%s Live Incident Queue\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[3]%s Safe Zones & Shelters\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[4]%s Protocols & Safety Guidelines\n", CLR_TH_PRIMARY, CLR_RESET);
        if (role == 1)
            printf(" %s[5]%s [Admin] Change Category / Delete Module\n", CLR_TH_ACCENT, CLR_RESET);
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        subChoice = dynReadInt();

        if (subChoice == 1) dynSubmitIncident(modName, cf);
        else if (subChoice == 2) dynViewManageIncidents(modName, cf, role);
        else if (subChoice == 3) dynSafeZonesMenu(modName, zf, role);
        else if (subChoice == 4) dynProtocolsMenu(modName, role);
        else if (subChoice == 5 && role == 1) {
            printf(" [1] Change Category/Theme  [2] Delete Module  [0] Cancel: ");
            int mc = dynReadInt();
            char names[20][50], types[20][40];
            int cnt = dynLoadModules(names, types, 20);
            if (mc == 1) {
                dynPickCategory(curType, sizeof(curType));
                for (int i = 0; i < cnt; i++) if (dynStrCaseEq(names[i], modName)) snprintf(types[i], 40, "%s", curType);
                dynSaveModules(names, types, cnt);
                printf(" %s[Success]: Updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
            } else if (mc == 2) {
                for (int i = 0; i < cnt; i++) if (dynStrCaseEq(names[i], modName)) {
                    for (int j = i; j < cnt - 1; j++) { strcpy(names[j], names[j + 1]); strcpy(types[j], types[j + 1]); }
                    cnt--; break;
                }
                dynSaveModules(names, types, cnt);
                printf(" %s[Success]: Module deleted!%s\n", CLR_BRIGHT_GREEN, CLR_RESET); pauseScreen();
                break;
            }
        }
    } while (subChoice != 0);

    setUITheme(THEME_MAIN);
}

#endif