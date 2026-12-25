 #ifndef SDRM_PRO_H
#define SDRM_PRO_H

#include "common.h"

// =========================================================
// INTERNAL HELPERS (CASE-INSENSITIVE SEARCH & SAFE CHOICE)
// =========================================================
static inline int sdrmStrContainsI(const char *text, const char *query) {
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

static inline int sdrmReadChoice(void) {
    int choice;
    if (scanf("%d", &choice) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return -1;
    }
    return choice;
}

// =========================================================
// 1. FLOOD DANGER ZONES & HISTORICAL INFOGRAPHIC HUB
// =========================================================
struct FloodDangerZone {
    const char *district;
    const char *riverBasin;
    const char *zoneLevel;   // RED, ORANGE, COASTAL
    int riskScore;           // 0-100
    const char *peakSeason;
    const char *primaryThreat;
};

static void viewFloodDangerZones(void) {
    const struct FloodDangerZone zones[] = {
        {"Sylhet",     "Surma - Kushiyara",    "RED",     96, "May - Aug", "Flash Flood & Hill Runoff"},
        {"Sunamganj",  "Surma - Jadukata",     "RED",     98, "May - Aug", "Haor Submersion & Breach"},
        {"Feni",       "Muhuri - Feni",        "RED",     94, "Jul - Sep", "Embankment Breach & Surge"},
        {"Noakhali",   "Noakhali Khal Basin",  "RED",     88, "Jul - Sep", "Severe Waterlogging"},
        {"Kurigram",   "Teesta - Brahmaputra", "RED",     91, "Jun - Sep", "Riverbank Erosion & Flood"},
        {"Cumilla",    "Gumti River Basin",    "ORANGE",  82, "Jul - Sep", "Dam Overflow & Flash Flood"},
        {"Sirajganj",  "Jamuna River Basin",   "ORANGE",  79, "Jul - Sep", "Char Land Submersion"},
        {"Gaibandha",  "Brahmaputra - Teesta", "ORANGE",  76, "Jun - Sep", "Monsoon Overbank Flood"},
        {"Khulna",     "Shibsa - Rupsha",      "COASTAL", 84, "May - Nov", "Cyclonic Tidal Surge"},
        {"Satkhira",   "Kholpetua - Kobadak",  "COASTAL", 86, "May - Nov", "Saline Polder Breach"},
        {"Coxs Bazar", "Bay of Bengal Coast",  "COASTAL", 89, "May - Nov", "Storm Surge & Landslide"}
    };
    int total = (int)(sizeof(zones) / sizeof(zones[0]));

    char filter[40] = "";
    clearScreen();
    printHeaderBox("BANGLADESH FLOOD DANGER ZONES MAP",
                   "District-Wise River Basin Risk Classification");

    printf(" %sFilter by District/River (or type 'all' to view all):%s ",
           CLR_BRIGHT_WHITE, CLR_RESET);
    scanf(" %39[^\n]", filter);
    if (strcmp(filter, "all") == 0 || strcmp(filter, "ALL") == 0) {
        filter[0] = '\0';
    }

    clearScreen();
    printHeaderBox("BANGLADESH FLOOD DANGER ZONES",
                   "Color Legend: [RED] Extreme  |  [ORANGE] High  |  [COASTAL] Surge");

    int shown = 0;
    for (int i = 0; i < total; i++) {
        if (!sdrmStrContainsI(zones[i].district, filter) &&
            !sdrmStrContainsI(zones[i].riverBasin, filter) &&
            !sdrmStrContainsI(zones[i].zoneLevel, filter)) {
            continue;
        }
        shown++;
        const char *badgeColor = CLR_BRIGHT_RED;
        if (strcmp(zones[i].zoneLevel, "ORANGE") == 0) badgeColor = CLR_BRIGHT_YELLOW;
        else if (strcmp(zones[i].zoneLevel, "COASTAL") == 0) badgeColor = CLR_BRIGHT_MAGENTA;

        printf(" %s[%-7s]%s %s%-11s%s | River: %-20s | Peak: %s\n",
               badgeColor, zones[i].zoneLevel, CLR_RESET,
               CLR_BOLD CLR_BRIGHT_WHITE, zones[i].district, CLR_RESET,
               zones[i].riverBasin, zones[i].peakSeason);
        printf("           Threat: %-29s | Risk: ", zones[i].primaryThreat);
        printProgressBar(zones[i].riskScore, 16, 1);
        printf("\n");
        printDivider(70);
    }

    if (shown == 0) {
        printf("\n %s[Info]: No danger zone matched '%s'.%s\n", CLR_YELLOW, filter, CLR_RESET);
    }
    pauseScreen();
}

static void viewFloodInfographic(void) {
    clearScreen();
    printHeaderBox("BANGLADESH MAJOR FLOODS: HISTORICAL INFOGRAPHIC",
                   "Submerged Area %, Affected Population & Estimated Economic Loss");

    printf("\n %s[1] COUNTRY SUBMERGED AREA COMPARISON (HISTORICAL PEAKS)%s\n",
           CLR_BOLD CLR_BRIGHT_CYAN, CLR_RESET);
    printDivider(70);

    printf(" %s1998 Deluge (68 Days)%s  ", CLR_BRIGHT_WHITE, CLR_RESET);
    printProgressBar(68, 28, 1);
    printf("  %s30M Affected | $2.8B Loss%s\n", CLR_BRIGHT_RED, CLR_RESET);

    printf(" %s1988 Catastrophic    %s  ", CLR_BRIGHT_WHITE, CLR_RESET);
    printProgressBar(61, 28, 1);
    printf("  %s45M Affected | $2.1B Loss%s\n", CLR_BRIGHT_RED, CLR_RESET);

    printf(" %s2004 Monsoon Flood   %s  ", CLR_BRIGHT_WHITE, CLR_RESET);
    printProgressBar(38, 28, 1);
    printf("  %s36M Affected | $2.2B Loss%s\n", CLR_BRIGHT_YELLOW, CLR_RESET);

    printf(" %s2022 Sylhet Flash    %s  ", CLR_BRIGHT_WHITE, CLR_RESET);
    printProgressBar(84, 28, 1);
    printf("  %s7.2M (Sylhet Basin %%)%s\n", CLR_BRIGHT_RED, CLR_RESET);

    printf(" %s2024 Eastern Flood   %s  ", CLR_BRIGHT_WHITE, CLR_RESET);
    printProgressBar(78, 28, 1);
    printf("  %s5.8M (Feni-Cumilla %%)%s\n", CLR_BRIGHT_RED, CLR_RESET);

    printf("\n %s[2] SECTOR-WISE DAMAGE BREAKDOWN (AVG. MAJOR FLOOD)%s\n",
           CLR_BOLD CLR_BRIGHT_CYAN, CLR_RESET);
    printDivider(70);
    printf("  * Agriculture & Crops    : "); printProgressBar(42, 20, 1); printf("  (Paddy & Fisheries)\n");
    printf("  * Roads & Embankments    : "); printProgressBar(29, 20, 1); printf("  (Dam Breaches & Culverts)\n");
    printf("  * Housing & Shelters     : "); printProgressBar(19, 20, 1); printf("  (Rural & Char Homes)\n");
    printf("  * Health & Clean Water   : "); printProgressBar(10, 20, 1); printf("  (Tube-wells & Sanitation)\n");

    printf("\n %s[KEY TAKEAWAY]:%s Early embankment repair + shelter readiness cuts loss by up to 45%%.\n",
           CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
    pauseScreen();
}

static void floodAnalyticsMenu(void) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("FLOOD ANALYTICS, DANGER ZONES & INFOGRAPHIC",
                       "Historical Loss Trends & River Basin Risk Map");
        printf(" %s[1]%s Bangladesh Flood Danger Zones (Search & Risk Meter)\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[2]%s Historical Flood Damage Infographic (1988 - 2024)\n", CLR_BRIGHT_CYAN, CLR_RESET);
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) viewFloodDangerZones();
        else if (choice == 2) viewFloodInfographic();
        else if (choice != 0) {
            printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

// =========================================================
// 2. EMBANKMENT (BADH) RISK, REPAIR & CONSTRUCTION TRACKER
// =========================================================
struct Embankment {
    int id;
    char name[60];
    char district[35];
    char river[30];
    char condition[35];     // Critical Breach, Severe Erosion, Weak, Stable
    char actionNeeded[45];  // Urgent Repair, Geo-bag Dumping, New Construction
    int progress;           // 0 to 100
    char status[25];        // Reported, Inspected, Under Repair, Completed
    char team[40];
};

static void seedEmbankments(void) {
    FILE *check = fopen("embankments.txt", "r");
    if (check != NULL) {
        fclose(check);
        return;
    }

    FILE *fp = fopen("embankments.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Muhuri River Main Embankment,Feni,Muhuri River,Critical Breach,Urgent Reconstruction,25,Under Repair,BWDB Feni Unit-1\n");
        fprintf(fp, "2,Surma Flood Protection Dam,Sunamganj,Surma River,Severe Erosion,Geo-bag & Concrete Block,45,Under Repair,Sylhet Eng Team\n");
        fprintf(fp, "3,Teesta Right Bank Dam,Kurigram,Teesta River,Weak / Cracks,Slope Reinforcement,70,Under Repair,Northern Dam Unit\n");
        fprintf(fp, "4,Polder 32 Coastal Embankment,Khulna,Shibsa River,Critical Surge Risk,Height Elevation +2m,15,Reported,Pending Assignment\n");
        fprintf(fp, "5,Gumti Left Bank Embankment,Cumilla,Gumti River,Critical Leak,Emergency Sandbagging,40,Under Repair,Cumilla Relief Eng\n");
        fprintf(fp, "6,Jamuna River Protection Badh,Sirajganj,Jamuna River,Stable (Monitored),Routine Inspection,95,Completed,Sirajganj BWDB\n");
        fclose(fp);
    }
}

static void viewEmbankments(int criticalOnly) {
    clearScreen();
    seedEmbankments();

    printHeaderBox(
        criticalOnly ? "CRITICAL EMBANKMENTS NEEDING URGENT REPAIR"
                     : "BANGLADESH EMBANKMENT (BADH) RISK & REPAIR TRACKER",
        "Live Structural Condition, Construction Progress & Team Status"
    );

    FILE *fp = fopen("embankments.txt", "r");
    struct Embankment e;
    int shown = 0, critCount = 0, doneCount = 0;

    if (fp != NULL) {
        while (fscanf(fp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                      &e.id, e.name, e.district, e.river, e.condition,
                      e.actionNeeded, &e.progress, e.status, e.team) == 9) {
            int isCrit = sdrmStrContainsI(e.condition, "Critical") ||
                         sdrmStrContainsI(e.condition, "Severe") ||
                         e.progress < 40;
            if (isCrit) critCount++;
            if (strcmp(e.status, "Completed") == 0 || e.progress >= 100) doneCount++;

            if (criticalOnly && !isCrit) continue;
            shown++;

            const char *condClr = CLR_BRIGHT_GREEN;
            if (sdrmStrContainsI(e.condition, "Critical") || sdrmStrContainsI(e.condition, "Severe"))
                condClr = CLR_BRIGHT_RED;
            else if (sdrmStrContainsI(e.condition, "Weak"))
                condClr = CLR_BRIGHT_YELLOW;

            const char *statClr = CLR_BRIGHT_YELLOW;
            if (strcmp(e.status, "Completed") == 0) statClr = CLR_BRIGHT_GREEN;
            else if (strcmp(e.status, "Reported") == 0) statClr = CLR_BRIGHT_RED;

            printf(" %s#%d%s %s%-32s%s | %s[%s]%s\n",
                   CLR_BRIGHT_CYAN, e.id, CLR_RESET,
                   CLR_BOLD CLR_BRIGHT_WHITE, e.name, CLR_RESET,
                   statClr, e.status, CLR_RESET);
            printf("    District : %-14s | River: %-15s | Cond: %s%s%s\n",
                   e.district, e.river, condClr, e.condition, CLR_RESET);
            printf("    Action   : %-25s | Team : %s\n", e.actionNeeded, e.team);
            printf("    Progress : ");
            printProgressBar(e.progress, 24, 0);
            printf("\n");
            printDivider(70);
        }
        fclose(fp);
    }

    if (shown == 0) {
        printf("\n %s[Info]: No embankment records found for this filter.%s\n", CLR_YELLOW, CLR_RESET);
    } else {
        printf(" %sSummary:%s Showing %d record(s) | %sCritical: %d%s | %sCompleted: %d%s\n",
               CLR_BOLD, CLR_RESET, shown,
               CLR_BRIGHT_RED, critCount, CLR_RESET,
               CLR_BRIGHT_GREEN, doneCount, CLR_RESET);
    }
    pauseScreen();
}

static void reportEmbankment(void) {
    clearScreen();
    seedEmbankments();

    struct Embankment e, temp;
    int lastId = 0, cChoice, aChoice;

    FILE *fp = fopen("embankments.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                      &temp.id, temp.name, temp.district, temp.river, temp.condition,
                      temp.actionNeeded, &temp.progress, temp.status, temp.team) == 9) {
            if (temp.id > lastId) lastId = temp.id;
        }
        fclose(fp);
    }
    e.id = lastId + 1;

    printHeaderBox("REPORT AT-RISK OR DAMAGED EMBANKMENT (BADH)",
                   "Citizen / Volunteer Infrastructure Early Warning");

    printf(" Embankment / Badh Name (no commas): ");
    scanf(" %59[^\n]", e.name);

    printf(" District Name (e.g., Feni, Sylhet): ");
    scanf(" %34[^\n]", e.district);

    printf(" River / Coastal Area Name: ");
    scanf(" %29[^\n]", e.river);

    printf("\n Select Observed Condition:\n");
    printf("   %s1.%s Critical Breach / Broken\n", CLR_BRIGHT_RED, CLR_RESET);
    printf("   %s2.%s Severe Erosion / Leak\n", CLR_BRIGHT_RED, CLR_RESET);
    printf("   %s3.%s Weak / Visible Cracks\n", CLR_BRIGHT_YELLOW, CLR_RESET);
    printf(" Enter choice (1-3): ");
    cChoice = sdrmReadChoice();

    if (cChoice == 1) strcpy(e.condition, "Critical Breach");
    else if (cChoice == 2) strcpy(e.condition, "Severe Erosion");
    else strcpy(e.condition, "Weak / Cracks");

    printf("\n Select Needed Engineering Work:\n");
    printf("   1. Urgent Reconstruction\n");
    printf("   2. Geo-bag Dumping & Sandbagging\n");
    printf("   3. New Construction / Height Elevation\n");
    printf(" Enter choice (1-3): ");
    aChoice = sdrmReadChoice();

    if (aChoice == 1) strcpy(e.actionNeeded, "Urgent Reconstruction");
    else if (aChoice == 2) strcpy(e.actionNeeded, "Geo-bag & Sandbagging");
    else strcpy(e.actionNeeded, "New Construction / Elevation");

    e.progress = 0;
    strcpy(e.status, "Reported");
    strcpy(e.team, "Pending Inspection");

    fp = fopen("embankments.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%d,%s,%s\n",
                e.id, e.name, e.district, e.river, e.condition,
                e.actionNeeded, e.progress, e.status, e.team);
        fclose(fp);
        logAuditEvent("FieldReport", "New At-Risk Embankment Reported");
        printf("\n %s[Success]: Embankment report logged! Tracking ID: #%d%s\n",
               CLR_BRIGHT_GREEN, e.id, CLR_RESET);
    }
    pauseScreen();
}

static void updateEmbankmentProgress(int role) {
    if (role != 1 && role != 3) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Admin or Authorized Volunteers can update repair progress!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    seedEmbankments();
    struct Embankment list[80];
    int count = 0;

    FILE *fp = fopen("embankments.txt", "r");
    if (fp != NULL) {
        while (count < 80 &&
               fscanf(fp, "%d,%59[^,],%34[^,],%29[^,],%34[^,],%44[^,],%d,%24[^,],%39[^\n]\n",
                      &list[count].id, list[count].name, list[count].district,
                      list[count].river, list[count].condition, list[count].actionNeeded,
                      &list[count].progress, list[count].status, list[count].team) == 9) {
            count++;
        }
        fclose(fp);
    }

    clearScreen();
    printHeaderBox("UPDATE EMBANKMENT REPAIR & CONSTRUCTION PROGRESS",
                   "Admin / Field Engineering Console");

    for (int i = 0; i < count; i++) {
        printf(" #%d %-30s (%-10s) | [%s] ",
               list[i].id, list[i].name, list[i].district, list[i].status);
        printProgressBar(list[i].progress, 12, 0);
        printf("\n");
    }
    printDivider(70);

    printf(" Enter Embankment ID to update (0 to cancel): ");
    int targetId = sdrmReadChoice();
    if (targetId <= 0) return;

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (list[i].id == targetId) {
            found = 1;
            printf("\n Updating: %s%s (%s)%s\n", CLR_BOLD, list[i].name, list[i].district, CLR_RESET);

            printf(" Enter New Completion Progress (0 - 100): ");
            int p = sdrmReadChoice();
            if (p < 0) p = 0;
            if (p > 100) p = 100;
            list[i].progress = p;

            printf(" Select New Status:\n   1. Reported\n   2. Inspected\n   3. Under Repair\n   4. Completed\n Choice: ");
            int s = sdrmReadChoice();
            if (s == 1) strcpy(list[i].status, "Reported");
            else if (s == 2) strcpy(list[i].status, "Inspected");
            else if (s == 3) strcpy(list[i].status, "Under Repair");
            else if (s == 4) {
                strcpy(list[i].status, "Completed");
                list[i].progress = 100;
                strcpy(list[i].condition, "Stable (Repaired)");
            }

            printf(" Assign / Update Engineering Team (no commas): ");
            scanf(" %39[^\n]", list[i].team);
            break;
        }
    }

    if (found) {
        fp = fopen("embankments.txt", "w");
        if (fp != NULL) {
            for (int i = 0; i < count; i++) {
                fprintf(fp, "%d,%s,%s,%s,%s,%s,%d,%s,%s\n",
                        list[i].id, list[i].name, list[i].district,
                        list[i].river, list[i].condition, list[i].actionNeeded,
                        list[i].progress, list[i].status, list[i].team);
            }
            fclose(fp);
        }
        logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Embankment Repair Progress");
        printf("\n %s[Success]: Embankment #%d updated successfully!%s\n",
               CLR_BRIGHT_GREEN, targetId, CLR_RESET);
    } else {
        printf("\n %s[Error]: Embankment ID #%d not found!%s\n", CLR_BRIGHT_RED, targetId, CLR_RESET);
    }
    pauseScreen();
}

static void embankmentMenu(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("BANGLADESH EMBANKMENT (BADH) MONITORING & REPAIR",
                       "Flood Defense Infrastructure  |  Report & Progress Tracking");
        printf(" %s[1]%s View All Embankments & Live Progress Bars\n", CLR_BRIGHT_CYAN, CLR_RESET);
        printf(" %s[2]%s Filter: Critical / Urgent Repair Needed Only\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[3]%s Report At-Risk or Broken Embankment\n", CLR_BRIGHT_YELLOW, CLR_RESET);
        if (role == 1 || role == 3) {
            printf(" %s[4]%s [Admin/Volunteer] Update Repair Progress (%%) & Status\n",
                   CLR_BRIGHT_GREEN, CLR_RESET);
        }
        printf(" %s[0]%s Back to Flood Module\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) viewEmbankments(0);
        else if (choice == 2) viewEmbankments(1);
        else if (choice == 3) reportEmbankment();
        else if (choice == 4 && (role == 1 || role == 3)) updateEmbankmentProgress(role);
        else if (choice != 0) {
            printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

// =========================================================
// 3. MAXED WEATHER, RAINFALL & RIVER DANGER MONITOR
// =========================================================
struct WeatherPro {
    char area[40];
    int tempC;
    int humidity;
    int windKmh;
    int rainfallMm;
    char riverName[30];
    int riverCm;        // +cm above danger level, -cm below danger level
    char condition[40];
    char signal[40];
};

static void seedWeatherPro(void) {
    FILE *check = fopen("weather_pro.txt", "r");
    if (check != NULL) {
        fclose(check);
        return;
    }

    FILE *fp = fopen("weather_pro.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "Sylhet,27,92,28,145,Surma,+48,Heavy Flash Rain,Signal 4 (Local Warning)\n");
        fprintf(fp, "Sunamganj,26,94,32,162,Surma,+65,Extreme Monsoon,Signal 5 (Danger)\n");
        fprintf(fp, "Feni,28,90,38,138,Muhuri,+52,Severe Waterlogging,Signal 5 (Danger)\n");
        fprintf(fp, "Coxs Bazar,29,88,54,110,Bay Coast,+30,Rough Sea & Squall,Signal 6 (Danger)\n");
        fprintf(fp, "Chattogram,29,85,42,88,Karnaphuli,+12,Gusty Wind & Rain,Signal 4 (Warning)\n");
        fprintf(fp, "Kurigram,27,89,24,95,Teesta,+22,Rising River Level,Signal 3 (Caution)\n");
        fprintf(fp, "Cumilla,28,86,30,104,Gumti,+18,Heavy Downpour,Signal 3 (Caution)\n");
        fprintf(fp, "Dhaka,31,74,14,18,Buriganga,-45,Partly Cloudy,No Signal\n");
        fclose(fp);
    }
}

static void printWeatherCard(const struct WeatherPro *w, int idx) {
    const char *riskTag = "SAFE";
    const char *riskClr = CLR_BRIGHT_GREEN;

    if (w->riverCm >= 30 || w->windKmh >= 45 || w->rainfallMm >= 130) {
        riskTag = "EXTREME";
        riskClr = CLR_BRIGHT_RED;
    } else if (w->riverCm > 0 || w->windKmh >= 30 || w->rainfallMm >= 60) {
        riskTag = "CAUTION";
        riskClr = CLR_BRIGHT_YELLOW;
    }

    printf(" %s%2d.%s %s%-12s%s %s[%-7s]%s | Temp: %2d C | Hum: %2d%% | Wind: %2d km/h | Rain: %3d mm\n",
           CLR_CYAN, idx, CLR_RESET,
           CLR_BOLD CLR_BRIGHT_WHITE, w->area, CLR_RESET,
           riskClr, riskTag, CLR_RESET,
           w->tempC, w->humidity, w->windKmh, w->rainfallMm);

    if (w->riverCm > 0) {
        printf("     River: %-11s (%s+%dcm ABOVE DANGER%s) | Alert: %s%s%s\n",
               w->riverName, CLR_BRIGHT_RED, w->riverCm, CLR_RESET,
               CLR_BRIGHT_YELLOW, w->signal, CLR_RESET);
    } else {
        printf("     River: %-11s (%s%dcm Safe Level%s)    | Alert: %s%s%s\n",
               w->riverName, CLR_BRIGHT_GREEN, w->riverCm, CLR_RESET,
               CLR_GREEN, w->signal, CLR_RESET);
    }
    printf("     Condition: %s\n", w->condition);
    printDivider(70);
}

static void viewWeatherPro(int highRiskOnly, const char *searchQuery) {
    clearScreen();
    seedWeatherPro();

    printHeaderBox(
        highRiskOnly ? "HIGH-RISK & FLOOD DANGER DISTRICTS (LIVE)"
                     : "BMD LIVE WEATHER, RAINFALL & RIVER LEVEL MONITOR",
        "Real-Time District Telemetry & Danger Level Tracking"
    );

    FILE *fp = fopen("weather_pro.txt", "r");
    struct WeatherPro w;
    int count = 0;

    if (fp != NULL) {
        while (fscanf(fp, " %39[^,],%d,%d,%d,%d,%29[^,],%d,%39[^,],%39[^\n]\n",
                      w.area, &w.tempC, &w.humidity, &w.windKmh, &w.rainfallMm,
                      w.riverName, &w.riverCm, w.condition, w.signal) == 9) {
            int isHigh = (w.riverCm >= 20 || w.windKmh >= 40 || w.rainfallMm >= 100);
            if (highRiskOnly && !isHigh) continue;
            if (searchQuery && searchQuery[0] != '\0' &&
                !sdrmStrContainsI(w.area, searchQuery) &&
                !sdrmStrContainsI(w.riverName, searchQuery)) {
                continue;
            }
            count++;
            printWeatherCard(&w, count);
        }
        fclose(fp);
    }

    if (count == 0) {
        printf("\n %s[Info]: No matching district weather records found.%s\n", CLR_YELLOW, CLR_RESET);
    }
    pauseScreen();
}

static void showBMDSignalGuidePro(void) {
    clearScreen();
    printHeaderBox("BMD CYCLONE & FLOOD WARNING SIGNAL GUIDE",
                   "Official Bangladesh Meteorological Department Standards");

    printf("\n %s[SIGNAL 1 - 3] CAUTIONARY%s\n", CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
    printf("   Squally weather, gusty wind (40-50 km/h). Keep radio/phone charged.\n");

    printf("\n %s[SIGNAL 4 - 7] DANGER%s\n", CLR_BOLD CLR_BRIGHT_YELLOW, CLR_RESET);
    printf("   Cyclone/flood likely. Prepare dry food, ORS saline, clean water & meds.\n");

    printf("\n %s[SIGNAL 8 - 10] GREAT DANGER%s\n", CLR_BOLD CLR_BRIGHT_RED, CLR_RESET);
    printf("   Severe storm surge imminent. Evacuate immediately to nearest shelter.\n\n");
    printDivider(70);
    printf(" %sRiver Alert Rule:%s Any reading %s> +0cm ABOVE DANGER%s requires active monitoring.\n",
           CLR_BOLD, CLR_RESET, CLR_BRIGHT_RED, CLR_RESET);
    pauseScreen();
}

static void weatherHazardReportsPro(void) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("CITIZEN WEATHER HAZARD REPORTS",
                       "Crowdsourced Waterlogging, Storm & Landslide Alerts");
        printf(" %s[1]%s Submit Local Weather Hazard Report\n", CLR_BRIGHT_YELLOW, CLR_RESET);
        printf(" %s[2]%s View Recent Citizen Reports\n", CLR_BRIGHT_CYAN, CLR_RESET);
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) {
            char area[40], hazard[60], note[120];
            printf("\n Area / District (no commas): ");
            scanf(" %39[^\n]", area);
            printf(" Hazard Type (e.g., Waterlogging / Thunderstorm): ");
            scanf(" %59[^\n]", hazard);
            printf(" Short Details (no commas): ");
            scanf(" %119[^\n]", note);

            FILE *fp = fopen("weather_reports.txt", "a");
            if (fp != NULL) {
                fprintf(fp, "%s,%s,%s\n", area, hazard, note);
                fclose(fp);
                logAuditEvent("Citizen", "Submitted Weather Hazard Report");
                printf("\n %s[Success]: Hazard report recorded!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            }
            pauseScreen();
        } else if (choice == 2) {
            clearScreen();
            printHeaderBox("RECENT CITIZEN WEATHER HAZARD REPORTS", "");
            FILE *fp = fopen("weather_reports.txt", "r");
            char area[40], hazard[60], note[120];
            int count = 0;
            if (fp != NULL) {
                while (fscanf(fp, " %39[^,],%59[^,],%119[^\n]\n", area, hazard, note) == 3) {
                    count++;
                    printf(" %s%d.%s [%s%s%s] - %s%s%s\n",
                           CLR_CYAN, count, CLR_RESET,
                           CLR_BRIGHT_YELLOW, area, CLR_RESET,
                           CLR_BOLD CLR_BRIGHT_WHITE, hazard, CLR_RESET);
                    printf("    Details: %s\n", note);
                    printDivider(70);
                }
                fclose(fp);
            }
            if (count == 0) printf("\n %s[Info]: No citizen weather reports submitted yet.%s\n", CLR_YELLOW, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

static void updateWeatherProAdmin(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Admin can update district weather & river data!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    seedWeatherPro();

    struct WeatherPro list[60], input;
    int count = 0, found = 0;

    FILE *fp = fopen("weather_pro.txt", "r");
    if (fp != NULL) {
        while (count < 60 &&
               fscanf(fp, " %39[^,],%d,%d,%d,%d,%29[^,],%d,%39[^,],%39[^\n]\n",
                      list[count].area, &list[count].tempC, &list[count].humidity,
                      &list[count].windKmh, &list[count].rainfallMm,
                      list[count].riverName, &list[count].riverCm,
                      list[count].condition, list[count].signal) == 9) {
            count++;
        }
        fclose(fp);
    }

    printHeaderBox("[ADMIN] UPDATE / ADD DISTRICT WEATHER & RIVER DATA", "");
    printf(" District Name (no commas): "); scanf(" %39[^\n]", input.area);
    printf(" Temperature (C): ");           input.tempC = sdrmReadChoice();
    printf(" Humidity (%%): ");              input.humidity = sdrmReadChoice();
    printf(" Wind Speed (km/h): ");         input.windKmh = sdrmReadChoice();
    printf(" 24h Rainfall (mm): ");         input.rainfallMm = sdrmReadChoice();
    printf(" Major River Name: ");          scanf(" %29[^\n]", input.riverName);
    printf(" River Level vs Danger (cm, e.g. +45 or -20): "); input.riverCm = sdrmReadChoice();
    printf(" Weather Condition: ");         scanf(" %39[^\n]", input.condition);
    printf(" BMD Warning Signal: ");        scanf(" %39[^\n]", input.signal);

    for (int i = 0; i < count; i++) {
        if (sdrmStrContainsI(list[i].area, input.area) && strlen(list[i].area) == strlen(input.area)) {
            list[i] = input;
            found = 1;
            break;
        }
    }
    if (!found && count < 60) list[count++] = input;

    fp = fopen("weather_pro.txt", "w");
    if (fp != NULL) {
        for (int i = 0; i < count; i++) {
            fprintf(fp, "%s,%d,%d,%d,%d,%s,%d,%s,%s\n",
                    list[i].area, list[i].tempC, list[i].humidity,
                    list[i].windKmh, list[i].rainfallMm,
                    list[i].riverName, list[i].riverCm,
                    list[i].condition, list[i].signal);
        }
        fclose(fp);
        logAuditEvent("Admin", "Updated District Weather & River Telemetry");
        printf("\n %s[Success]: Weather data for '%s' %s!%s\n",
               CLR_BRIGHT_GREEN, input.area, found ? "updated" : "added", CLR_RESET);
    }
    pauseScreen();
}

static void weatherMenuPro(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("WEATHER, RAINFALL & RIVER MONITOR (PRO)",
                       "BMD Live Warnings  |  River Danger Levels  |  Hazard Desk");
        printf(" %s[1]%s Live All-District Weather & River Levels\n", CLR_BRIGHT_CYAN, CLR_RESET);
        printf(" %s[2]%s High-Risk / Danger Districts Only\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[3]%s Search Weather by District or River Name\n", CLR_BRIGHT_BLUE, CLR_RESET);
        printf(" %s[4]%s BMD Storm & Cyclone Signal Guide\n", CLR_BRIGHT_YELLOW, CLR_RESET);
        printf(" %s[5]%s Local Citizen Weather Hazard Reports\n", CLR_WHITE, CLR_RESET);
        if (role == 1) {
            printf(" %s[6]%s [Admin] Update / Add District Weather & River Data\n",
                   CLR_BRIGHT_RED, CLR_RESET);
        }
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) viewWeatherPro(0, "");
        else if (choice == 2) viewWeatherPro(1, "");
        else if (choice == 3) {
            char q[40];
            printf("\n Enter District or River Name: ");
            scanf(" %39[^\n]", q);
            viewWeatherPro(0, q);
        }
        else if (choice == 4) showBMDSignalGuidePro();
        else if (choice == 5) weatherHazardReportsPro();
        else if (choice == 6 && role == 1) updateWeatherProAdmin(role);
        else if (choice != 0) {
            printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif