#ifndef RODELA_H
#define RODELA_H

#include "common.h"
#include <ctype.h>

/* ========================================================================
   RODELA MODULE — FIRE HAZARD, RESCUE, EVACUATION SHELTERS & BLOOD DONORS
   Adapted & Theme-Synced for SDRM v4.0 (Ember Coral Theme)
   ======================================================================== */

#define RODELA_FIRE_FILE        "fire_reports.txt"
#define RODELA_WATER_FILE       "water_sources.txt"
#define RODELA_BUILDING_FILE    "hazard_buildings.txt"
#define RODELA_RESCUE_FILE      "rescue_status.txt"
#define RODELA_SHELTER_FILE     "fire_shelters.txt"
#define RODELA_SHELTER_TEMP     "fire_shelters_temp.txt"
#define RODELA_SHELTER_BACKUP   "fire_shelters_backup.txt"
#define RODELA_DONOR_FILE       "blood_donors.txt"
#define RODELA_DONOR_TEMP       "blood_donors_temp.txt"
#define RODELA_DONOR_BACKUP     "blood_donors_backup.txt"

/* ---------------- INTERNAL SAFE HELPERS ---------------- */
static inline void rodelaSanitizePipe(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|' || str[i] == '\r' || str[i] == '\n') {
            str[i] = ' ';
        }
    }
}

static inline int rodelaCiContains(const char *haystack, const char *needle) {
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

static inline int rodelaCiEquals(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

static inline void rodelaReadLine(const char *prompt, char *buffer, int size) {
    int ch;
    size_t length;

    if (size <= 0) return;
    if (prompt && prompt[0] != '\0') {
        printf("%s%s%s", CLR_BRIGHT_WHITE, prompt, CLR_RESET);
        fflush(stdout);
    }

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    while (length > 0 && (buffer[length - 1] == '\n' || buffer[length - 1] == '\r')) {
        buffer[--length] = '\0';
    }
    if (length == (size_t)(size - 1)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard overflow characters */
        }
    }
}

static inline int rodelaReadInt(const char *prompt, int min, int max) {
    char input[40];
    char *end;
    long value;

    while (1) {
        rodelaReadLine(prompt, input, (int)sizeof(input));
        if (input[0] == '\0') continue;

        value = strtol(input, &end, 10);
        while (*end == ' ' || *end == '\t') end++;

        if (*end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf(" %s[Error]: Invalid input! Enter a number between %d and %d.%s\n",
               CLR_BRIGHT_RED, min, max, CLR_RESET);
    }
}

static inline int rodelaReplaceFile(const char *tempName,
                                    const char *fileName,
                                    const char *backupName) {
    remove(backupName);
    if (rename(fileName, backupName) != 0) {
        printf(" %s[Error]: Could not prepare file for update.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        remove(tempName);
        return 0;
    }
    if (rename(tempName, fileName) != 0) {
        printf(" %s[Error]: Save failed. Restoring original data.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        (void)rename(backupName, fileName);
        remove(tempName);
        return 0;
    }
    remove(backupName);
    return 1;
}

static inline int rodelaCountLines(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;
    char buf[300];
    int cnt = 0;
    while (fgets(buf, sizeof(buf), fp) != NULL) {
        if (strlen(buf) > 2) cnt++;
    }
    fclose(fp);
    return cnt;
}

/* ---------------- AUTO-SEED DEFAULT DATA (FIRST RUN) ---------------- */
static inline void rodelaEnsureSeeded(void) {
    static int seeded = 0;
    if (seeded) return;
    seeded = 1;

    FILE *fp;

    fp = fopen(RODELA_FIRE_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_FIRE_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Mirpur 10 Market | Electrical Short Circuit | 2nd floor smoke reported\n");
            fprintf(fp, "Chawkbazar Old Dhaka | Chemical Warehouse | High heat hazard near lane 4\n");
            fclose(fp);
        }
    }

    fp = fopen(RODELA_WATER_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_WATER_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Mirpur 14 Police Staff Pond | Mirpur 14 Dhaka | High-volume pump access\n");
            fprintf(fp, "Hatirjheel Fire Hydrant Point 3 | Rampura Bridge | 24/7 pressurized line\n");
            fprintf(fp, "Dhanmondi Lake Intake Gate | Road 8A Dhanmondi | Emergency tanker refill\n");
            fclose(fp);
        }
    }

    fp = fopen(RODELA_BUILDING_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_BUILDING_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Al-Amin Chemical Storage | Chawkbazar | Narrow road, flammable drums\n");
            fprintf(fp, "Old Textile Arcade | Mirpur 11 | Blocked emergency stair exit\n");
            fclose(fp);
        }
    }

    fp = fopen(RODELA_RESCUE_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_RESCUE_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Mirpur 10 Market | 3 Fire Units On-Site | Under Control & Cooling\n");
            fclose(fp);
        }
    }

    fp = fopen(RODELA_SHELTER_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_SHELTER_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Mirpur Indoor Stadium Assembly|Mirpur 10 Dhaka|600|110\n");
            fprintf(fp, "Dhaka Medical Burn Triage Hall|Shahbag Dhaka|250|190\n");
            fprintf(fp, "Uttara Sector 7 Field Camp|Uttara Dhaka|400|65\n");
            fclose(fp);
        }
    }

    fp = fopen(RODELA_DONOR_FILE, "r");
    if (fp != NULL) fclose(fp);
    else {
        fp = fopen(RODELA_DONOR_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "Nafis Rahman|O+|01711900101|Mirpur 14 Dhaka|1\n");
            fprintf(fp, "Tasnim Akter|A+|01819900202|Dhanmondi Dhaka|1\n");
            fprintf(fp, "Sabbir Hossain|B+|01911900303|Uttara Dhaka|1\n");
            fprintf(fp, "Mehnaz Karim|AB-|01612900404|Mohammadpur Dhaka|0\n");
            fclose(fp);
        }
    }
}

/* ========================================================================
   PART 1: FIRE INCIDENTS, WATER SOURCES, HAZARD BUILDINGS & RESCUE STATUS
   ======================================================================== */
static inline void rodelaAddFireLine(const char *filename, const char *title,
                                     const char *prompt, const char *auditAction) {
    clearScreen();
    printHeaderBox(title, "Fire & Structural Hazard Operations Log");

    char line[250];
    rodelaReadLine(prompt, line, (int)sizeof(line));

    if (line[0] == '\0') {
        printf("\n %s[Error]: Empty record cancelled!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("\n %s[Error]: Could not open file to save record!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    fprintf(fp, "%s\n", line);
    fclose(fp);
    logAuditEvent("FireModule", auditAction);

    printf("\n %s[Success]: Record saved successfully!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    pauseScreen();
}

static inline void rodelaViewFireLines(const char *filename, const char *title, const char *subtitle) {
    clearScreen();
    printHeaderBox(title, subtitle);

    FILE *fp = fopen(filename, "r");
    char line[300];
    int count = 0;

    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            line[strcspn(line, "\r\n")] = '\0';
            if (line[0] == '\0') continue;
            count++;
            printf(" %s[%d]%s %s\n", CLR_TH_PRIMARY, count, CLR_RESET, line);
            printDivider(70);
        }
        fclose(fp);
    }

    if (count == 0) {
        printf(" %s[Info]: No records available yet.%s\n", CLR_DIM, CLR_RESET);
    } else {
        printf(" %sTotal Records:%s %s%d%s\n", CLR_DIM, CLR_RESET, CLR_BRIGHT_WHITE, count, CLR_RESET);
    }
    pauseScreen();
}

/* ========================================================================
   PART 2: FIRE EVACUATION SHELTER REGISTRY (Upgraded with Progress Bars)
   ======================================================================== */
static inline void rodelaAddShelter(void) {
    clearScreen();
    printHeaderBox("FIRE EVACUATION: ADD NEW SHELTER",
                   "Register Safe Assembly Point or Burn Triage Center");

    char name[80], area[80];
    rodelaReadLine(" Shelter Name   : ", name, (int)sizeof(name));
    rodelaReadLine(" Location / Area: ", area, (int)sizeof(area));
    rodelaSanitizePipe(name);
    rodelaSanitizePipe(area);

    int capacity = rodelaReadInt(" Total Capacity : ", 1, 1000000);
    int occupied = rodelaReadInt(" Current Count  : ", 0, capacity);

    if (name[0] == '\0' || area[0] == '\0') {
        printf("\n %s[Error]: Shelter name and location cannot be empty!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    FILE *fp = fopen(RODELA_SHELTER_FILE, "a");
    if (fp == NULL) {
        printf("\n %s[Error]: Unable to open fire shelter file!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    fprintf(fp, "%s|%s|%d|%d\n", name, area, capacity, occupied);
    fclose(fp);
    logAuditEvent("Admin", "Added Fire Evacuation Shelter");

    printf("\n %s[Success]: Evacuation shelter '%s' added!%s\n", CLR_BRIGHT_GREEN, name, CLR_RESET);
    pauseScreen();
}

static inline void rodelaViewShelters(void) {
    clearScreen();
    printHeaderBox("FIRE EVACUATION SHELTERS & ASSEMBLY POINTS",
                   "Live Occupancy Load & Available Seats");

    FILE *fp = fopen(RODELA_SHELTER_FILE, "r");
    char name[80], area[80], line[250];
    int capacity, occupied, count = 0;

    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%79[^|]|%79[^|]|%d|%d", name, area, &capacity, &occupied) == 4) {
                count++;
                int pct = (capacity > 0) ? (occupied * 100) / capacity : 0;
                const char *stLbl = (occupied >= capacity) ? "FULL" : (pct >= 75 ? "LIMITED" : "AVAILABLE");
                const char *stClr = (occupied >= capacity) ? CLR_BRIGHT_RED
                                  : (pct >= 75 ? CLR_TH_ACCENT : CLR_BRIGHT_GREEN);

                printf(" %s#%d%s %s%-36s%s | %s[%s]%s\n",
                       CLR_TH_PRIMARY, count, CLR_RESET,
                       CLR_BRIGHT_WHITE, name, CLR_RESET, stClr, stLbl, CLR_RESET);
                printf("    Area      : %-32s | Free Seats: %d\n", area, capacity - occupied);
                printf("    Occupancy : %3d / %-4d ", occupied, capacity);
                printProgressBar(pct, 20, 1);
                printf("\n");
                printDivider(70);
            }
        }
        fclose(fp);
    }

    if (count == 0) {
        printf(" %s[Info]: No evacuation shelters recorded yet.%s\n", CLR_DIM, CLR_RESET);
    }
    pauseScreen();
}

static inline void rodelaSearchShelter(void) {
    clearScreen();
    printHeaderBox("SEARCH EVACUATION SHELTER BY AREA",
                   "Case-Insensitive Area / District Lookup");

    char search[80], line[250], name[80], area[80];
    int capacity, occupied, found = 0;

    rodelaReadLine(" Enter Area / Keyword: ", search, (int)sizeof(search));
    if (search[0] == '\0') {
        printf("\n %s[Error]: Search keyword cannot be empty!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf("\n");
    printDivider(70);
    FILE *fp = fopen(RODELA_SHELTER_FILE, "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%79[^|]|%79[^|]|%d|%d", name, area, &capacity, &occupied) == 4 &&
                (rodelaCiContains(area, search) || rodelaCiContains(name, search))) {
                found++;
                int pct = (capacity > 0) ? (occupied * 100) / capacity : 0;
                printf(" %s[%d]%s %s%s%s — %s\n",
                       CLR_TH_PRIMARY, found, CLR_RESET, CLR_BRIGHT_WHITE, name, CLR_RESET, area);
                printf("     Seats: %d/%d (Free: %d)  ", occupied, capacity, capacity - occupied);
                printProgressBar(pct, 16, 1);
                printf("\n");
                printDivider(70);
            }
        }
        fclose(fp);
    }

    if (!found) {
        printf(" %s[Info]: No matching shelter found for '%s'.%s\n", CLR_DIM, search, CLR_RESET);
    }
    pauseScreen();
}

static inline void rodelaUpdateShelter(void) {
    clearScreen();
    printHeaderBox("UPDATE EVACUATION SHELTER CAPACITY",
                   "Adjust Total Capacity & Current Occupancy");

    FILE *fp = fopen(RODELA_SHELTER_FILE, "r");
    if (fp == NULL) {
        printf(" %s[Info]: No shelter records found.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    char target[80], line[250], name[80], area[80];
    int capacity, occupied, found = 0;

    rodelaReadLine(" Enter Shelter Name (exact): ", target, (int)sizeof(target));
    if (target[0] == '\0') {
        fclose(fp);
        return;
    }

    FILE *temp = fopen(RODELA_SHELTER_TEMP, "w");
    if (temp == NULL) {
        fclose(fp);
        printf(" %s[Error]: Unable to create temporary file!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%79[^|]|%79[^|]|%d|%d", name, area, &capacity, &occupied) == 4) {
            if (rodelaCiEquals(name, target) && !found) {
                printf("\n Found: %s%s%s (%s) | Current: %d / %d\n",
                       CLR_BRIGHT_WHITE, name, CLR_RESET, area, occupied, capacity);
                int newCap = rodelaReadInt(" New Total Capacity : ", 1, 1000000);
                int newOcc = rodelaReadInt(" New Occupied Count : ", 0, newCap);
                fprintf(temp, "%s|%s|%d|%d\n", name, area, newCap, newOcc);
                found = 1;
            } else {
                fputs(line, temp);
            }
        } else {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        remove(RODELA_SHELTER_TEMP);
        printf("\n %s[Error]: Shelter '%s' not found!%s\n", CLR_BRIGHT_RED, target, CLR_RESET);
    } else if (rodelaReplaceFile(RODELA_SHELTER_TEMP, RODELA_SHELTER_FILE, RODELA_SHELTER_BACKUP)) {
        logAuditEvent("Admin", "Updated Fire Evacuation Shelter");
        printf("\n %s[Success]: Shelter capacity updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    }
    pauseScreen();
}

void rodelaShelterMenu(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("FIRE EVACUATION SHELTERS & ASSEMBLY HUB",
                       "Safe Zones, Capacity Bars & Area Lookup");

        printf(" %s[1]%s %sView Evacuation Shelters & Occupancy%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf(" %s[2]%s %sSearch Shelter by Area%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        if (role == 1 || role == 3) {
            printf(" %s[3]%s %sUpdate Shelter Capacity%s %s(Admin / Volunteer)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        }
        if (role == 1) {
            printf(" %s[4]%s %sAdd New Evacuation Shelter%s %s(Admin)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack to Fire Module%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);

        int maxOpt = (role == 1) ? 4 : (role == 3 ? 3 : 2);
        choice = rodelaReadInt(" Enter choice: ", 0, maxOpt);

        if (choice == 1) rodelaViewShelters();
        else if (choice == 2) rodelaSearchShelter();
        else if (choice == 3 && (role == 1 || role == 3)) rodelaUpdateShelter();
        else if (choice == 4 && role == 1) rodelaAddShelter();
    } while (choice != 0);
}

/* ========================================================================
   PART 3: EMERGENCY BLOOD DONOR REGISTRY (Role-Protected Phone Privacy)
   ======================================================================== */
static inline void rodelaAddDonor(void) {
    clearScreen();
    printHeaderBox("EMERGENCY BLOOD BANK: ADD DONOR",
                   "Burn & Trauma Emergency Blood Network");

    char name[80], group[10], phone[25], area[80];
    rodelaReadLine(" Donor Full Name : ", name, (int)sizeof(name));
    rodelaReadLine(" Blood Group (e.g. O+, A-, AB+): ", group, (int)sizeof(group));
    rodelaReadLine(" Phone Number    : ", phone, (int)sizeof(phone));
    rodelaReadLine(" Location / Area : ", area, (int)sizeof(area));

    rodelaSanitizePipe(name);
    rodelaSanitizePipe(group);
    rodelaSanitizePipe(phone);
    rodelaSanitizePipe(area);

    int available = rodelaReadInt(" Availability (1 = Available, 0 = Not Available): ", 0, 1);

    if (name[0] == '\0' || group[0] == '\0' || phone[0] == '\0' || area[0] == '\0') {
        printf("\n %s[Error]: All donor fields are required!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    FILE *fp = fopen(RODELA_DONOR_FILE, "a");
    if (fp == NULL) {
        printf("\n %s[Error]: Unable to open blood donor file!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    fprintf(fp, "%s|%s|%s|%s|%d\n", name, group, phone, area, available);
    fclose(fp);
    logAuditEvent("Admin", "Registered Emergency Blood Donor");

    printf("\n %s[Success]: Blood donor '%s' (%s) registered!%s\n",
           CLR_BRIGHT_GREEN, name, group, CLR_RESET);
    pauseScreen();
}

static inline void rodelaViewDonors(int role) {
    clearScreen();
    printHeaderBox("EMERGENCY BLOOD DONOR DIRECTORY",
                   (role == 1 || role == 3)
                   ? "Full Contact Access Enabled (Admin / Volunteer)"
                   : "Privacy Mode: Contact Numbers Visible to Admin / Volunteers");

    FILE *fp = fopen(RODELA_DONOR_FILE, "r");
    char line[250], name[80], group[10], phone[25], area[80];
    int available, count = 0;

    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%79[^|]|%9[^|]|%24[^|]|%79[^|]|%d",
                       name, group, phone, area, &available) == 5) {
                count++;
                printf(" %s[%d]%s %s%-22s%s | Group: %s%-4s%s | %s[%s]%s\n",
                       CLR_TH_PRIMARY, count, CLR_RESET,
                       CLR_BRIGHT_WHITE, name, CLR_RESET,
                       CLR_BRIGHT_RED, group, CLR_RESET,
                       available ? CLR_BRIGHT_GREEN : CLR_DIM,
                       available ? "Available" : "Unavailable", CLR_RESET);
                printf("     Area  : %-28s", area);
                if (role == 1 || role == 3) {
                    printf(" | Phone: %s%s%s\n", CLR_TH_ACCENT, phone, CLR_RESET);
                } else {
                    printf(" | Phone: %s[Protected - Contact Rescue Desk]%s\n", CLR_DIM, CLR_RESET);
                }
                printDivider(70);
            }
        }
        fclose(fp);
    }

    if (count == 0) {
        printf(" %s[Info]: No blood donor records found.%s\n", CLR_DIM, CLR_RESET);
    }
    pauseScreen();
}

static inline void rodelaSearchDonor(int role) {
    clearScreen();
    printHeaderBox("SEARCH BLOOD DONOR BY GROUP",
                   "Instant Trauma & Burn Blood Group Match");

    char searchGroup[10], line[250], name[80], group[10], phone[25], area[80];
    int available, found = 0;

    rodelaReadLine(" Enter Blood Group (e.g. O+, A+, B-): ", searchGroup, (int)sizeof(searchGroup));
    if (searchGroup[0] == '\0') return;

    printf("\n");
    printDivider(70);
    FILE *fp = fopen(RODELA_DONOR_FILE, "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%79[^|]|%9[^|]|%24[^|]|%79[^|]|%d",
                       name, group, phone, area, &available) == 5 &&
                rodelaCiEquals(group, searchGroup)) {
                found++;
                printf(" %s[%d]%s %s%-22s%s | Group: %s%-4s%s | %s[%s]%s\n",
                       CLR_TH_PRIMARY, found, CLR_RESET,
                       CLR_BRIGHT_WHITE, name, CLR_RESET,
                       CLR_BRIGHT_RED, group, CLR_RESET,
                       available ? CLR_BRIGHT_GREEN : CLR_DIM,
                       available ? "Available" : "Unavailable", CLR_RESET);
                printf("     Area  : %-28s", area);
                if (role == 1 || role == 3) {
                    printf(" | Phone: %s%s%s\n", CLR_TH_ACCENT, phone, CLR_RESET);
                } else {
                    printf(" | Phone: %s[Protected]%s\n", CLR_DIM, CLR_RESET);
                }
                printDivider(70);
            }
        }
        fclose(fp);
    }

    if (!found) {
        printf(" %s[Info]: No donor found with blood group '%s'.%s\n", CLR_DIM, searchGroup, CLR_RESET);
    }
    pauseScreen();
}

static inline void rodelaUpdateDonor(void) {
    clearScreen();
    printHeaderBox("UPDATE BLOOD DONOR AVAILABILITY",
                   "Mark Donor as Available or Unavailable");

    FILE *fp = fopen(RODELA_DONOR_FILE, "r");
    if (fp == NULL) {
        printf(" %s[Info]: No donor records found.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    char target[80], line[250], name[80], group[10], phone[25], area[80];
    int available, found = 0;

    rodelaReadLine(" Enter Donor Name (exact): ", target, (int)sizeof(target));
    if (target[0] == '\0') {
        fclose(fp);
        return;
    }

    FILE *temp = fopen(RODELA_DONOR_TEMP, "w");
    if (temp == NULL) {
        fclose(fp);
        printf(" %s[Error]: Unable to create temporary donor file!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%79[^|]|%9[^|]|%24[^|]|%79[^|]|%d",
                   name, group, phone, area, &available) == 5) {
            if (rodelaCiEquals(name, target) && !found) {
                printf("\n Donor: %s%s%s (%s) | Current: %s\n",
                       CLR_BRIGHT_WHITE, name, CLR_RESET, group,
                       available ? "Available" : "Unavailable");
                int newStatus = rodelaReadInt(" New Status (1 = Available, 0 = Unavailable): ", 0, 1);
                fprintf(temp, "%s|%s|%s|%s|%d\n", name, group, phone, area, newStatus);
                found = 1;
            } else {
                fputs(line, temp);
            }
        } else {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        remove(RODELA_DONOR_TEMP);
        printf("\n %s[Error]: Donor '%s' not found!%s\n", CLR_BRIGHT_RED, target, CLR_RESET);
    } else if (rodelaReplaceFile(RODELA_DONOR_TEMP, RODELA_DONOR_FILE, RODELA_DONOR_BACKUP)) {
        logAuditEvent("Admin", "Updated Blood Donor Availability");
        printf("\n %s[Success]: Donor availability updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    }
    pauseScreen();
}

void rodelaDonorMenu(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("EMERGENCY BLOOD DONOR NETWORK",
                       "Burn, Fire & Trauma Rapid Blood Support");

        printf(" %s[1]%s %sView Blood Donor List%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf(" %s[2]%s %sSearch by Blood Group%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        if (role == 1 || role == 3) {
            printf(" %s[3]%s %sUpdate Donor Availability%s %s(Admin / Volunteer)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        }
        if (role == 1) {
            printf(" %s[4]%s %sRegister New Blood Donor%s %s(Admin)%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack to Fire Module%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);

        int maxOpt = (role == 1) ? 4 : (role == 3 ? 3 : 2);
        choice = rodelaReadInt(" Enter choice: ", 0, maxOpt);

        if (choice == 1) rodelaViewDonors(role);
        else if (choice == 2) rodelaSearchDonor(role);
        else if (choice == 3 && (role == 1 || role == 3)) rodelaUpdateDonor();
        else if (choice == 4 && role == 1) rodelaAddDonor();
    } while (choice != 0);
}

/* ========================================================================
   PART 4: MAIN FIRE MODULE MENU (SDRM v4.0 EMBER CORAL THEME)
   ======================================================================== */
void fireMenu(int role) {
    rodelaEnsureSeeded();
    int choice;

    do {
        setUITheme(THEME_FIRE);
        clearScreen();
        printHeaderBox("FIRE & STRUCTURAL HAZARD MANAGEMENT MODULE",
                       "Man-Made Hazard  |  Fire Dispatch, Hydrants, Shelters & Blood Bank");

        int fireCnt   = rodelaCountLines(RODELA_FIRE_FILE);
        int waterCnt  = rodelaCountLines(RODELA_WATER_FILE);
        int bldgCnt   = rodelaCountLines(RODELA_BUILDING_FILE);
        int rescueCnt = rodelaCountLines(RODELA_RESCUE_FILE);
        int resPct    = (fireCnt > 0) ? (rescueCnt * 100) / fireCnt : 100;
        if (resPct > 100) resPct = 100;

        printf(" %sLive Status:%s Incidents: %s%d%s | Hydrants: %s%d%s | Hazards: %s%d%s | Response: ",
               CLR_DIM, CLR_RESET,
               CLR_BRIGHT_RED, fireCnt, CLR_RESET,
               CLR_BRIGHT_WHITE, waterCnt, CLR_RESET,
               CLR_TH_ACCENT, bldgCnt, CLR_RESET);
        printProgressBar(resPct, 12, 0);
        printf("\n");
        printDivider(70);

        printf(" %s[1]%s %sReport Fire Incident%s %s(Emergency Alert Log)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sView Live Fire Reports%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[3]%s %sWater Sources & Hydrants%s %s(View%s)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET,
               CLR_DIM, (role == 1 || role == 3) ? " / Add Enabled" : " Only", CLR_RESET);
        printf(" %s[4]%s %sHazard Building Registry%s %s(View%s)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET,
               CLR_DIM, (role == 1 || role == 3) ? " / Add Enabled" : " Only", CLR_RESET);
        printf(" %s[5]%s %sFire Rescue Status Log%s %s(Live Field Updates)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[6]%s %sEvacuation Shelters & Assembly Hub%s %s[LIVE CAPACITY]%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[7]%s %sEmergency Blood Donor Network%s %s[TRAUMA / BURN]%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_TH_ACCENT, CLR_RESET);
        printf("\n %s[0]%s %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);

        choice = rodelaReadInt(" Enter choice: ", 0, 7);

        if (choice == 1) {
            rodelaAddFireLine(RODELA_FIRE_FILE,
                              "REPORT NEW FIRE INCIDENT",
                              " Location, Fire Type & Details: ",
                              "Reported Fire Incident");
        } else if (choice == 2) {
            rodelaViewFireLines(RODELA_FIRE_FILE,
                                "LIVE FIRE INCIDENT REPORTS",
                                "Active & Logged Fire Emergencies (Dial 16163 / 999)");
        } else if (choice == 3) {
            int sub;
            do {
                clearScreen();
                printHeaderBox("FIRE WATER SOURCES & HYDRANTS",
                               "Nearest Tanker Refill & Pressurized Hydrant Points");
                printf(" %s[1]%s View Water Sources\n", CLR_TH_PRIMARY, CLR_RESET);
                if (role == 1 || role == 3) {
                    printf(" %s[2]%s Add New Water Source %s(Admin / Volunteer)%s\n",
                           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET);
                }
                printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
                printDivider(70);
                sub = rodelaReadInt(" Enter choice: ", 0, (role == 1 || role == 3) ? 2 : 1);
                if (sub == 1) {
                    rodelaViewFireLines(RODELA_WATER_FILE, "WATER SOURCES & HYDRANTS",
                                        "Verified Firefighting Water Intake Locations");
                } else if (sub == 2 && (role == 1 || role == 3)) {
                    rodelaAddFireLine(RODELA_WATER_FILE, "ADD FIRE WATER SOURCE",
                                      " Water Source Name, Area & Access Info: ",
                                      "Added Fire Water Source");
                }
            } while (sub != 0);
        } else if (choice == 4) {
            int sub;
            do {
                clearScreen();
                printHeaderBox("HAZARD BUILDING REGISTRY",
                               "High-Risk Chemical, Narrow-Lane & Blocked-Exit Buildings");
                printf(" %s[1]%s View Hazard Buildings\n", CLR_TH_PRIMARY, CLR_RESET);
                if (role == 1 || role == 3) {
                    printf(" %s[2]%s Add Hazard Building Info %s(Admin / Volunteer)%s\n",
                           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET);
                }
                printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
                printDivider(70);
                sub = rodelaReadInt(" Enter choice: ", 0, (role == 1 || role == 3) ? 2 : 1);
                if (sub == 1) {
                    rodelaViewFireLines(RODELA_BUILDING_FILE, "HAZARD BUILDING REGISTRY",
                                        "Flagged Structural & Flammable Risk Sites");
                } else if (sub == 2 && (role == 1 || role == 3)) {
                    rodelaAddFireLine(RODELA_BUILDING_FILE, "ADD HAZARD BUILDING",
                                      " Building Name, Location & Hazard Details: ",
                                      "Added Hazard Building Record");
                }
            } while (sub != 0);
        } else if (choice == 5) {
            int sub;
            do {
                clearScreen();
                printHeaderBox("FIRE RESCUE STATUS LOG",
                               "On-Site Fire Service Unit Progress & Clearance");
                printf(" %s[1]%s View Rescue Status Updates\n", CLR_TH_PRIMARY, CLR_RESET);
                if (role == 1 || role == 3) {
                    printf(" %s[2]%s Log Rescue Status Update %s(Admin / Volunteer)%s\n",
                           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET);
                }
                printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
                printDivider(70);
                sub = rodelaReadInt(" Enter choice: ", 0, (role == 1 || role == 3) ? 2 : 1);
                if (sub == 1) {
                    rodelaViewFireLines(RODELA_RESCUE_FILE, "FIRE RESCUE STATUS",
                                        "Live Unit Deployment & Incident Control Logs");
                } else if (sub == 2 && (role == 1 || role == 3)) {
                    rodelaAddFireLine(RODELA_RESCUE_FILE, "LOG FIRE RESCUE STATUS",
                                      " Incident Location / Unit & Status Update: ",
                                      "Updated Fire Rescue Status");
                }
            } while (sub != 0);
        } else if (choice == 6) {
            rodelaShelterMenu(role);
        } else if (choice == 7) {
            rodelaDonorMenu(role);
        }
    } while (choice != 0);

    setUITheme(THEME_MAIN);
}

#endif /* RODELA_H */