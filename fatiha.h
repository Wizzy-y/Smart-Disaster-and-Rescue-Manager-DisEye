#ifndef FATIHA_H
#define FATIHA_H

/* =========================================================================
   FATIHA MODULE: DENGUE MANAGEMENT SYSTEM
   Roles: 1 = Admin | 2 = Citizen / Patient | 3 = Volunteer
   ========================================================================= */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* ---------------- 1. BASIC INPUT HELPERS ---------------- */

/* Clears leftover characters from the keyboard buffer after scanf */
void dngClearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* Safely reads an integer from the user */
int dngReadInt(void) {
    int num;
    if (scanf("%d", &num) != 1) {
        dngClearBuffer();
        return -1;
    }
    dngClearBuffer();
    return num;
}

/* Safely reads a long integer (used for platelet counts like 150000) */
long dngReadLong(void) {
    long num;
    if (scanf("%ld", &num) != 1) {
        dngClearBuffer();
        return -1;
    }
    dngClearBuffer();
    return num;
}

/* Reads a full line of text (including spaces) and removes the Enter key */
void dngReadText(char text[], int maxLen) {
    if (fgets(text, maxLen, stdin) != NULL) {
        int len = strlen(text);
        if (len > 0 && text[len - 1] == '\n') {
            text[len - 1] = '\0';
        } else {
            dngClearBuffer();
        }
        /* Replace '|' with '/' so it doesn't break our text file format */
        for (int i = 0; text[i] != '\0'; i++) {
            if (text[i] == '|') text[i] = '/';
        }
    } else {
        text[0] = '\0';
    }
}

/* Compares two strings ignoring uppercase/lowercase (e.g., "b+" == "B+") */
int dngSameText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i])) {
            return 0; /* Not the same */
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0'); /* 1 if exact match, 0 if not */
}

/* ---------------- 2. DATA STRUCTURES (STRUCTS) ---------------- */

#define MAX_ITEMS 150

struct WaterReport {
    int id;
    char location[100];
    char description[100];
    char reportedBy[30];
    char status[25];      /* Reported -> Sprayed -> Cleared */
    char verifiedBy[30];
};

struct AreaReport {
    int id;
    char areaName[100];
    int casesCount;
    char riskLevel[25];   /* Pending Review / High Risk / Moderate Risk / Low Risk / Cleaned / Safe */
    char details[150];
};

struct BloodDonor {
    char username[30];
    char fullName[50];
    char bloodGroup[10];
    char phone[20];
    char area[100];
    int isAvailable;      /* 1 = Available, 0 = Unavailable */
};

struct DengueTask {
    int id;
    char areaName[100];
    char taskType[40];    /* Fogging Spray / Mosquito Cleaning / Larvicide Drive */
    char volunteer[30];
    char status[25];      /* Pending / In Progress / Completed */
    char notes[120];
};

struct Hospital {
    int id;
    char name[80];
    char area[50];
    int generalBeds;
    int icuBeds;
    char bedStatus[20];   /* Available / Limited / Full */
    char testInfo[60];
    char hotline[25];
};

struct PlateletSOS {
    int sosId;
    char patientName[50];
    char bloodGroup[10];
    int bagsNeeded;
    char hospitalName[80];
    char phone[20];
    char urgency[20];     /* Critical / Urgent / Moderate */
    char matchedDonor[50];
    char status[20];      /* Pending -> Matched -> Fulfilled */
};

struct FoggingSchedule {
    int id;
    char area[60];
    char date[25];
    char team[50];
    char driveType[35];
    char status[20];      /* Scheduled / Completed */
};

/* ---------------- 3. DEFAULT PRE-LOADED DATA ---------------- */

struct WaterReport waterList[MAX_ITEMS] = {
    {1, "Mirpur-10, Road 4 (Behind Primary School)", "Clogged drain & stagnant rainwater with larvae", "rafi_citizen", "Reported", "Unassigned"},
    {2, "Uttara Sector 7, Park Lane Alley", "Discarded tires & plastic buckets holding water", "citizen_09", "Sprayed", "volunteer_01"},
    {3, "Dhanmondi Road 27, Construction Basement", "Deep stagnant rainwater pool near residential block", "faisal_bd", "Reported", "Unassigned"},
    {4, "Mugda Medical College Back Gate Drain", "Blocked municipal drain requiring larvicide", "nadia_dhk", "Cleared", "sadia_vol"}
};
int waterCount = 4;

struct AreaReport areaList[MAX_ITEMS] = {
    {1, "Mirpur-10 & Kazipara", 48, "High Risk", "Dense residential blocks, multiple construction sites"},
    {2, "Mugda & Bashabo", 36, "High Risk", "High patient admission rate near Mugda Medical"},
    {3, "Uttara Sector 7", 19, "Moderate Risk", "Ongoing fogging drive and drain cleanup"},
    {4, "Dhanmondi Lake Zone", 8, "Low Risk", "Regular larvicide spraying active"},
    {5, "Gulshan-2 Diplomatic Zone", 2, "Cleaned / Safe", "All stagnant water spots cleared & verified"}
};
int areaCount = 5;

struct BloodDonor donorList[MAX_ITEMS] = {
    {"tanvir_vol", "Tanvir Ahmed", "B+", "01711-223344", "Mirpur-10, Dhaka", 1},
    {"sadia_vol", "Sadia Islam", "O+", "01819-556677", "Dhanmondi, Dhaka", 1},
    {"kamrul_bd", "Kamrul Ahsan", "A+", "01614-404040", "Mugda, Dhaka", 1},
    {"nayeem_h", "Nayeem Hasan", "O-", "01711-101010", "Uttara Sector 7, Dhaka", 1},
    {"tanjila_r", "Tanjila Rahman", "AB+", "01515-505050", "Banani, Dhaka", 1},
    {"mahmud_99", "Mahmudul Hasan", "B-", "01812-202020", "Mohammadpur, Dhaka", 1}
};
int donorCount = 6;

struct DengueTask taskList[MAX_ITEMS] = {
    {101, "Mirpur-10 & Kazipara", "Fogging Spray", "volunteer_01", "In Progress", "North block sprayed; south lane remaining"},
    {102, "Mugda & Bashabo", "Mosquito Cleaning", "sadia_vol", "Pending", "Assigned for drain larvicide treatment"},
    {103, "Dhanmondi Road 27", "Larvicide Drive", "volunteer_01", "Completed", "Basement water treated and owner notified"}
};
int taskCount = 3;

struct Hospital hospitalList[MAX_ITEMS] = {
    {1, "Mugda Medical College & Hospital", "Mugda, Dhaka", 24, 4, "Limited", "NS1 + CBC 24/7 (Govt Free / BDT 100)", "02-7275021"},
    {2, "Dhaka Medical College Hospital (DMCH)", "Bakshibazar, Dhaka", 18, 2, "Limited", "Dedicated Dengue Ward + NS1/CBC 24/7", "02-55165088"},
    {3, "DNCC Dedicated Dengue Hospital", "Mohakhali, Dhaka", 65, 12, "Available", "24/7 Dengue Desk, NS1, CBC & Platelet Support", "01713-091936"},
    {4, "Kurmitola General Hospital", "Cantonment / Uttara", 32, 5, "Available", "NS1 Antigen & CBC Lab (08:00 AM - 10:00 PM)", "02-55062388"},
    {5, "Popular Diagnostic & Hospital", "Dhanmondi-2, Dhaka", 10, 3, "Limited", "24/7 NS1 + CBC + Apheresis Platelet Unit", "10636"}
};
int hospitalCount = 5;

struct PlateletSOS sosList[MAX_ITEMS] = {
    {501, "Tariqul Islam", "B+", 2, "Mugda Medical College & Hospital", "01712-998877", "Critical", "Unassigned", "Pending"},
    {502, "Farhana Akter", "O+", 1, "Dhaka Medical College Hospital (DMCH)", "01815-443322", "Urgent", "Sadia Islam (01819-556677)", "Matched"},
    {503, "Mehedi Hasan", "A+", 2, "DNCC Dedicated Dengue Hospital", "01911-665544", "Critical", "Unassigned", "Pending"}
};
int sosCount = 3;

struct FoggingSchedule foggingList[MAX_ITEMS] = {
    {301, "Mirpur-10 & Kazipara (Ward 3)", "2026-12-05 (08:30 AM)", "DNCC Squad Alpha", "Adulticide Fogging", "Scheduled"},
    {302, "Mugda & Bashabo (Ward 6)", "2026-12-06 (09:00 AM)", "DSCC Rapid Vector Team", "Larvicide & Fogging", "Scheduled"},
    {303, "Uttara Sector 7 (Ward 1)", "2026-12-07 (04:30 PM)", "DNCC North Unit", "Adulticide Fogging", "Scheduled"},
    {304, "Dhanmondi Lake & Road 27", "2026-12-03 (08:00 AM)", "DSCC Zone-1 Team", "Larvicide Spray", "Completed"}
};
int foggingCount = 4;

char centralWarning[200] = "ALERT: High Aedes mosquito breeding risk after recent rain in Mirpur & Mugda! Clear stagnant water every 3 days.";
int dataLoaded = 0;

/* ---------------- 4. SAVING & LOADING FILES ---------------- */

void saveAllFiles(void) {
    FILE *fp;

    fp = fopen("dengue_water_reports.txt", "w");
    if (fp) {
        for (int i = 0; i < waterCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s\n", waterList[i].id, waterList[i].location, waterList[i].description, waterList[i].reportedBy, waterList[i].status, waterList[i].verifiedBy);
        fclose(fp);
    }

    fp = fopen("dengue_area_reports.txt", "w");
    if (fp) {
        for (int i = 0; i < areaCount; i++)
            fprintf(fp, "%d|%s|%d|%s|%s\n", areaList[i].id, areaList[i].areaName, areaList[i].casesCount, areaList[i].riskLevel, areaList[i].details);
        fclose(fp);
    }

    fp = fopen("dengue_donors.txt", "w");
    if (fp) {
        for (int i = 0; i < donorCount; i++)
            fprintf(fp, "%s|%s|%s|%s|%s|%d\n", donorList[i].username, donorList[i].fullName, donorList[i].bloodGroup, donorList[i].phone, donorList[i].area, donorList[i].isAvailable);
        fclose(fp);
    }

    fp = fopen("dengue_tasks.txt", "w");
    if (fp) {
        for (int i = 0; i < taskCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s\n", taskList[i].id, taskList[i].areaName, taskList[i].taskType, taskList[i].volunteer, taskList[i].status, taskList[i].notes);
        fclose(fp);
    }

    fp = fopen("dengue_hospitals.txt", "w");
    if (fp) {
        for (int i = 0; i < hospitalCount; i++)
            fprintf(fp, "%d|%s|%s|%d|%d|%s|%s|%s\n", hospitalList[i].id, hospitalList[i].name, hospitalList[i].area, hospitalList[i].generalBeds, hospitalList[i].icuBeds, hospitalList[i].bedStatus, hospitalList[i].testInfo, hospitalList[i].hotline);
        fclose(fp);
    }

    fp = fopen("dengue_platelet_sos.txt", "w");
    if (fp) {
        for (int i = 0; i < sosCount; i++)
            fprintf(fp, "%d|%s|%s|%d|%s|%s|%s|%s|%s\n", sosList[i].sosId, sosList[i].patientName, sosList[i].bloodGroup, sosList[i].bagsNeeded, sosList[i].hospitalName, sosList[i].phone, sosList[i].urgency, sosList[i].matchedDonor, sosList[i].status);
        fclose(fp);
    }

    fp = fopen("dengue_fogging_schedule.txt", "w");
    if (fp) {
        for (int i = 0; i < foggingCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s\n", foggingList[i].id, foggingList[i].area, foggingList[i].date, foggingList[i].team, foggingList[i].driveType, foggingList[i].status);
        fclose(fp);
    }

    fp = fopen("dengue_warning.txt", "w");
    if (fp) {
        fprintf(fp, "%s\n", centralWarning);
        fclose(fp);
    }
}

void loadAllFiles(void) {
    if (dataLoaded == 1) return;
    dataLoaded = 1;

    FILE *fp;
    char line[512];

    /* 1. Load Water Reports */
    fp = fopen("dengue_water_reports.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; waterList[i].id = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(waterList[i].location, p);
            p = strtok(NULL, "|"); if (p) strcpy(waterList[i].description, p);
            p = strtok(NULL, "|"); if (p) strcpy(waterList[i].reportedBy, p);
            p = strtok(NULL, "|"); if (p) strcpy(waterList[i].status, p);
            p = strtok(NULL, "|"); if (p) strcpy(waterList[i].verifiedBy, p);
            i++;
        }
        if (i > 0) waterCount = i;
        fclose(fp);
    }

    /* 2. Load Area Reports */
    fp = fopen("dengue_area_reports.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; areaList[i].id = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(areaList[i].areaName, p);
            p = strtok(NULL, "|"); if (p) areaList[i].casesCount = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(areaList[i].riskLevel, p);
            p = strtok(NULL, "|"); if (p) strcpy(areaList[i].details, p);
            i++;
        }
        if (i > 0) areaCount = i;
        fclose(fp);
    }

    /* 3. Load Blood Donors */
    fp = fopen("dengue_donors.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; strcpy(donorList[i].username, p);
            p = strtok(NULL, "|"); if (p) strcpy(donorList[i].fullName, p);
            p = strtok(NULL, "|"); if (p) strcpy(donorList[i].bloodGroup, p);
            p = strtok(NULL, "|"); if (p) strcpy(donorList[i].phone, p);
            p = strtok(NULL, "|"); if (p) strcpy(donorList[i].area, p);
            p = strtok(NULL, "|"); if (p) donorList[i].isAvailable = atoi(p);
            i++;
        }
        if (i > 0) donorCount = i;
        fclose(fp);
    }

    /* 4. Load Tasks */
    fp = fopen("dengue_tasks.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; taskList[i].id = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(taskList[i].areaName, p);
            p = strtok(NULL, "|"); if (p) strcpy(taskList[i].taskType, p);
            p = strtok(NULL, "|"); if (p) strcpy(taskList[i].volunteer, p);
            p = strtok(NULL, "|"); if (p) strcpy(taskList[i].status, p);
            p = strtok(NULL, "|"); if (p) strcpy(taskList[i].notes, p);
            i++;
        }
        if (i > 0) taskCount = i;
        fclose(fp);
    }

    /* 5. Load Hospitals */
    fp = fopen("dengue_hospitals.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; hospitalList[i].id = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(hospitalList[i].name, p);
            p = strtok(NULL, "|"); if (p) strcpy(hospitalList[i].area, p);
            p = strtok(NULL, "|"); if (p) hospitalList[i].generalBeds = atoi(p);
            p = strtok(NULL, "|"); if (p) hospitalList[i].icuBeds = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(hospitalList[i].bedStatus, p);
            p = strtok(NULL, "|"); if (p) strcpy(hospitalList[i].testInfo, p);
            p = strtok(NULL, "|"); if (p) strcpy(hospitalList[i].hotline, p);
            i++;
        }
        if (i > 0) hospitalCount = i;
        fclose(fp);
    }

    /* 6. Load Platelet SOS */
    fp = fopen("dengue_platelet_sos.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; sosList[i].sosId = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].patientName, p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].bloodGroup, p);
            p = strtok(NULL, "|"); if (p) sosList[i].bagsNeeded = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].hospitalName, p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].phone, p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].urgency, p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].matchedDonor, p);
            p = strtok(NULL, "|"); if (p) strcpy(sosList[i].status, p);
            i++;
        }
        if (i > 0) sosCount = i;
        fclose(fp);
    }

    /* 7. Load Fogging Schedule */
    fp = fopen("dengue_fogging_schedule.txt", "r");
    if (fp) {
        int i = 0;
        while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; foggingList[i].id = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(foggingList[i].area, p);
            p = strtok(NULL, "|"); if (p) strcpy(foggingList[i].date, p);
            p = strtok(NULL, "|"); if (p) strcpy(foggingList[i].team, p);
            p = strtok(NULL, "|"); if (p) strcpy(foggingList[i].driveType, p);
            p = strtok(NULL, "|"); if (p) strcpy(foggingList[i].status, p);
            i++;
        }
        if (i > 0) foggingCount = i;
        fclose(fp);
    }

    /* 8. Load Warning Message */
    fp = fopen("dengue_warning.txt", "r");
    if (fp) {
        if (fgets(centralWarning, sizeof(centralWarning), fp)) {
            centralWarning[strcspn(centralWarning, "\r\n")] = '\0';
        }
        fclose(fp);
    }

    saveAllFiles(); /* Creates default files on first run */
}

/* ---------------- 5. SHARED FEATURES (BLOOD DONORS) ---------------- */

void registerBloodDonor(void) {
    clearScreen();
    printHeaderBox("BLOOD & PLATELET DONOR REGISTRATION", "Join the Emergency Donor List");

    printf(" Enter Username: ");
    dngReadText(donorList[donorCount].username, 30);

    printf(" Enter Full Name: ");
    dngReadText(donorList[donorCount].fullName, 50);

    printf(" Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    dngReadText(donorList[donorCount].bloodGroup, 10);

    printf(" Phone Number: ");
    dngReadText(donorList[donorCount].phone, 20);

    printf(" Area / Location: ");
    dngReadText(donorList[donorCount].area, 100);

    donorList[donorCount].isAvailable = 1;
    donorCount++;
    saveAllFiles();
    logAuditEvent("DengueModule", "New Blood Donor Registered");

    printf("\n [Success] Registered as an active blood/platelet donor!\n");
    pauseScreen();
}

void bloodDonorMenu(void) {
    clearScreen();
    printHeaderBox("BLOOD & PLATELET DONOR DIRECTORY", "Find or Become a Donor");
    printf(" [1] Register as a New Donor\n");
    printf(" [2] Search Donors by Blood Group\n");
    printf(" [3] View All Registered Donors\n");
    printf(" [0] Back\n");
    printDivider(70);
    printf(" Enter option: ");

    int choice = dngReadInt();
    if (choice == 1) {
        registerBloodDonor();
    } else if (choice == 2) {
        char searchGroup[10];
        int found = 0;
        printf("\n Enter Blood Group to search (e.g., B+, O+): ");
        dngReadText(searchGroup, 10);

        printDivider(85);
        printf(" %-14s | %-18s | %-6s | %-14s | %-22s\n", "Username", "Full Name", "Blood", "Phone", "Area");
        printDivider(85);

        for (int i = 0; i < donorCount; i++) {
            if (donorList[i].isAvailable == 1 && dngSameText(donorList[i].bloodGroup, searchGroup)) {
                printf(" %-14s | %-18s | %-6s | %-14s | %-22s\n",
                       donorList[i].username, donorList[i].fullName, donorList[i].bloodGroup, donorList[i].phone, donorList[i].area);
                found = 1;
            }
        }
        if (found == 0) printf(" No available donors found for %s.\n", searchGroup);
        pauseScreen();
    } else if (choice == 3) {
        printDivider(85);
        printf(" %-14s | %-18s | %-6s | %-14s | %-22s\n", "Username", "Full Name", "Blood", "Phone", "Area");
        printDivider(85);
        for (int i = 0; i < donorCount; i++) {
            printf(" %-14s | %-18s | %-6s | %-14s | %-22s\n",
                   donorList[i].username, donorList[i].fullName, donorList[i].bloodGroup, donorList[i].phone, donorList[i].area);
        }
        pauseScreen();
    }
}

/* ---------------- 6. CITIZEN / PATIENT FUNCTIONS (Role 2) ---------------- */

void citizenSymptomChecker(void) {
    int score = 0;
    clearScreen();
    printHeaderBox("SMART DENGUE SYMPTOM CHECKER", "Answer 1 for Yes, 0 for No");

    printf(" 1. Sudden high fever (104 F / 40 C)? (1/0): ");
    if (dngReadInt() == 1) score += 2;

    printf(" 2. Severe headache or pain behind eyes? (1/0): ");
    if (dngReadInt() == 1) score += 2;

    printf(" 3. Muscle or joint pain? (1/0): ");
    if (dngReadInt() == 1) score += 2;

    printf(" 4. Skin rashes, nausea, or vomiting? (1/0): ");
    if (dngReadInt() == 1) score += 1;

    printf(" 5. Bleeding from nose or gums? (1/0): ");
    if (dngReadInt() == 1) score += 3;

    printDivider(70);
    if (score >= 6) {
        printf(" RESULT: HIGH DENGUE RISK! Consult a doctor and take an NS1/CBC test immediately.\n");
    } else if (score >= 3) {
        printf(" RESULT: MODERATE RISK. Rest, drink plenty of fluids/ORS, and monitor temperature.\n");
    } else {
        printf(" RESULT: LOW RISK. Stay hydrated and keep monitoring symptoms.\n");
    }
    printDivider(70);
    pauseScreen();
}

void citizenSymptomInfo(void) {
    clearScreen();
    printHeaderBox("DENGUE SYMPTOMS & WARNING SIGNS", "Basic Health Information");
    printf(" Common Symptoms:\n");
    printf("  - High fever (104 F / 40 C)\n");
    printf("  - Severe muscle/joint pain & pain behind eyes\n");
    printf("  - Nausea, vomiting, and red skin rashes\n\n");
    printf(" Emergency Warning Signs (Go to Hospital Immediately):\n");
    printf("  - Severe stomach pain & persistent vomiting\n");
    printf("  - Bleeding gums or nosebleed\n");
    printf("  - Sudden drop in blood platelet count\n");
    pauseScreen();
}

void citizenReportWater(void) {
    clearScreen();
    printHeaderBox("REPORT DIRTY / STAGNANT WATER", "Help Stop Mosquito Breeding");

    waterList[waterCount].id = waterCount + 1;
    printf(" Enter Location Address: ");
    dngReadText(waterList[waterCount].location, 100);

    printf(" Describe Stagnant Water Spot: ");
    dngReadText(waterList[waterCount].description, 100);

    strcpy(waterList[waterCount].reportedBy, "Citizen");
    strcpy(waterList[waterCount].status, "Reported");
    strcpy(waterList[waterCount].verifiedBy, "Unassigned");

    waterCount++;
    saveAllFiles();
    logAuditEvent("Citizen", "Reported Stagnant Water");

    printf("\n [Success] Report #%d submitted for volunteer cleanup!\n", waterCount);
    pauseScreen();
}

void citizenReportArea(void) {
    clearScreen();
    printHeaderBox("REPORT DENGUE-AFFECTED AREA", "Community Outbreak Alert");

    areaList[areaCount].id = areaCount + 1;
    printf(" Enter Area / Location Name: ");
    dngReadText(areaList[areaCount].areaName, 100);

    printf(" Estimated Number of Dengue Cases: ");
    int c = dngReadInt();
    areaList[areaCount].casesCount = (c > 0) ? c : 1;

    printf(" Extra Details (e.g., near school/market): ");
    dngReadText(areaList[areaCount].details, 150);

    strcpy(areaList[areaCount].riskLevel, "Pending Review");

    areaCount++;
    saveAllFiles();
    logAuditEvent("Citizen", "Reported Dengue Area");

    printf("\n [Success] Area report submitted for Admin review!\n");
    pauseScreen();
}

void citizenAwareness(void) {
    clearScreen();
    printHeaderBox("DENGUE AWARENESS & LIVE ALERT", "Stay Safe from Aedes Mosquitoes");
    printf(" LIVE WARNING: %s\n\n", centralWarning);
    printf(" Prevention Rules:\n");
    printf("  1. Empty stagnant water from flower pots, tires, and buckets every 3 days.\n");
    printf("  2. Sleep under a mosquito net (even during daytime naps).\n");
    printf("  3. Wear full-sleeve clothing during morning and evening.\n");
    printf("  4. Use mosquito repellent spray or cream.\n");
    pauseScreen();
}

void viewHotspotsAndFogging(void) {
    clearScreen();
    printHeaderBox("DENGUE HOTSPOTS & FOGGING SCHEDULE", "Live Outbreak Zones & Spray Dates");
    printf(" WARNING: %s\n", centralWarning);

    printf("\n --- AREA RISK ZONES ---\n");
    printf(" %-3s | %-25s | %-5s | %-15s | %-30s\n", "ID", "Area", "Cases", "Risk Level", "Notes");
    printDivider(90);
    for (int i = 0; i < areaCount; i++) {
        printf(" %-3d | %-25s | %-5d | %-15s | %-30s\n",
               areaList[i].id, areaList[i].areaName, areaList[i].casesCount, areaList[i].riskLevel, areaList[i].details);
    }

    printf("\n --- FOGGING & SPRAY SCHEDULE ---\n");
    printf(" %-4s | %-28s | %-21s | %-22s | %-10s\n", "ID", "Ward / Area", "Date & Time", "Team", "Status");
    printDivider(90);
    for (int i = 0; i < foggingCount; i++) {
        printf(" %-4d | %-28s | %-21s | %-22s | %-10s\n",
               foggingList[i].id, foggingList[i].area, foggingList[i].date, foggingList[i].team, foggingList[i].status);
    }
    pauseScreen();
}

void viewHospitals(void) {
    clearScreen();
    printHeaderBox("DENGUE HOSPITAL, ICU & TEST DIRECTORY", "Live Bed Availability");
    printf(" %-3s | %-34s | %-18s | %-4s | %-3s | %-9s | %-12s\n", "ID", "Hospital Name", "Area", "Gen", "ICU", "Status", "Hotline");
    printDivider(94);
    for (int i = 0; i < hospitalCount; i++) {
        printf(" %-3d | %-34s | %-18s | %-4d | %-3d | %-9s | %-12s\n",
               hospitalList[i].id, hospitalList[i].name, hospitalList[i].area,
               hospitalList[i].generalBeds, hospitalList[i].icuBeds, hospitalList[i].bedStatus, hospitalList[i].hotline);
        printf("     -> Lab Info: %s\n", hospitalList[i].testInfo);
    }
    printDivider(94);
    printf(" DGHS Dengue Helpline: 16263  |  National Emergency: 999\n");
    pauseScreen();
}

void citizenPlateletSOS(void) {
    clearScreen();
    printHeaderBox("EMERGENCY BLOOD & PLATELET SOS BOARD", "Urgent Transfusion Requests");
    printf(" %-5s | %-16s | %-5s | %-4s | %-28s | %-9s | %-11s\n", "SOS#", "Patient", "Group", "Bags", "Hospital", "Urgency", "Status");
    printDivider(92);
    for (int i = 0; i < sosCount; i++) {
        printf(" %-5d | %-16s | %-5s | %-4d | %-28s | %-9s | %-11s\n",
               sosList[i].sosId, sosList[i].patientName, sosList[i].bloodGroup,
               sosList[i].bagsNeeded, sosList[i].hospitalName, sosList[i].urgency, sosList[i].status);
    }
    printDivider(92);
    printf(" [1] Post New Platelet / Blood SOS Request\n");
    printf(" [2] View Matched Donor Contact Details\n");
    printf(" [0] Back\n");
    printf(" Enter choice: ");

    int opt = dngReadInt();
    if (opt == 1) {
        sosList[sosCount].sosId = 501 + sosCount;

        printf(" Patient Name: ");
        dngReadText(sosList[sosCount].patientName, 50);

        printf(" Required Blood Group (e.g. B+, O+): ");
        dngReadText(sosList[sosCount].bloodGroup, 10);

        printf(" Bags Needed: ");
        int bags = dngReadInt();
        sosList[sosCount].bagsNeeded = (bags > 0) ? bags : 1;

        printf(" Hospital Name: ");
        dngReadText(sosList[sosCount].hospitalName, 80);

        printf(" Contact Phone: ");
        dngReadText(sosList[sosCount].phone, 20);

        printf(" Urgency (Critical / Urgent / Moderate): ");
        dngReadText(sosList[sosCount].urgency, 20);

        strcpy(sosList[sosCount].matchedDonor, "Unassigned");
        strcpy(sosList[sosCount].status, "Pending");

        sosCount++;
        saveAllFiles();
        logAuditEvent("Citizen", "Posted Platelet SOS");

        printf("\n [Success] SOS #%d posted live!\n", sosList[sosCount - 1].sosId);
        pauseScreen();
    } else if (opt == 2) {
        printf("\n --- MATCHED DONOR DETAILS ---\n");
        for (int i = 0; i < sosCount; i++) {
            printf(" SOS#%d (%s | %s): Status = %s | Donor = %s | Attendant = %s\n",
                   sosList[i].sosId, sosList[i].patientName, sosList[i].bloodGroup,
                   sosList[i].status, sosList[i].matchedDonor, sosList[i].phone);
        }
        pauseScreen();
    }
}

void citizenFeverMonitor(void) {
    clearScreen();
    printHeaderBox("PLATELET & FEVER-DAY MONITOR", "Clinical Phase & Medicine Safety");

    printf(" Enter Current Day of Fever (1 to 7+): ");
    int day = dngReadInt();

    printf(" Enter Latest Platelet Count (e.g., 120000 or 45000): ");
    long platelets = dngReadLong();

    printDivider(70);
    if (day >= 3 && day <= 6) {
        printf(" FEVER PHASE (Day %d): CRITICAL WINDOW! Watch closely for warning signs.\n", day);
    } else if (day <= 2) {
        printf(" FEVER PHASE (Day %d): Early Febrile Phase — Get an NS1 Antigen test.\n", day);
    } else {
        printf(" FEVER PHASE (Day %d): Recovery Phase — Continue fluids and follow-up CBC.\n", day);
    }

    if (platelets < 20000) {
        printf(" PLATELETS (%ld): EMERGENCY (<20,000)! Immediate hospital admission needed!\n", platelets);
    } else if (platelets < 50000) {
        printf(" PLATELETS (%ld): HIGH RISK (<50,000)! Visit a Dengue Hospital today.\n", platelets);
    } else if (platelets < 100000) {
        printf(" PLATELETS (%ld): MODERATE WARNING (<100,000). Repeat CBC test every 24 hours.\n", platelets);
    } else {
        printf(" PLATELETS (%ld): STABLE RANGE (>=100,000).\n", platelets);
    }

    printf("\n SAFE CARE GUIDE:\n");
    printf("  [DO]    Take ONLY Paracetamol (Napa/Ace) for fever.\n");
    printf("  [DO]    Drink 2.5 - 3 Liters of fluids daily (ORS, coconut water, soup).\n");
    printf("  [DON'T] NEVER take Aspirin, Ibuprofen, Diclofenac, or painkillers!\n");
    printDivider(70);
    pauseScreen();
}

/* ---------------- 7. ADMIN FUNCTIONS (Role 1) ---------------- */

void adminViewAllReports(void) {
    clearScreen();
    printHeaderBox("[ADMIN] ALL WATER & AREA REPORTS", "Citizen Submissions");

    printf(" --- Stagnant Water Reports (%d) ---\n", waterCount);
    for (int i = 0; i < waterCount; i++) {
        printf(" [%d] %-34s | Status: %-8s | Verified: %-12s | %s\n",
               waterList[i].id, waterList[i].location, waterList[i].status, waterList[i].verifiedBy, waterList[i].description);
    }

    printf("\n --- Dengue Location Reports (%d) ---\n", areaCount);
    for (int i = 0; i < areaCount; i++) {
        printf(" [%d] %-24s | Cases: %-3d | Risk: %-15s | %s\n",
               areaList[i].id, areaList[i].areaName, areaList[i].casesCount, areaList[i].riskLevel, areaList[i].details);
    }
    pauseScreen();
}

void adminCategorizeRisk(void) {
    clearScreen();
    printHeaderBox("[ADMIN] CATEGORIZE AREA RISK LEVEL", "Set Hotspot Status");

    for (int i = 0; i < areaCount; i++) {
        printf(" [%d] %-26s | Cases: %-3d | Current: %s\n", i + 1, areaList[i].areaName, areaList[i].casesCount, areaList[i].riskLevel);
    }

    printf("\n Select Location Number to update (0 to back): ");
    int idx = dngReadInt();
    if (idx < 1 || idx > areaCount) return;

    printf(" Choose Risk Level:\n");
    printf("  [1] High Risk\n  [2] Moderate Risk\n  [3] Low Risk\n  [4] Cleaned / Safe\n");
    printf(" Enter choice (1-4): ");
    int cat = dngReadInt();

    if (cat == 1) strcpy(areaList[idx - 1].riskLevel, "High Risk");
    else if (cat == 2) strcpy(areaList[idx - 1].riskLevel, "Moderate Risk");
    else if (cat == 3) strcpy(areaList[idx - 1].riskLevel, "Low Risk");
    else if (cat == 4) strcpy(areaList[idx - 1].riskLevel, "Cleaned / Safe");
    else return;

    saveAllFiles();
    logAuditEvent("Admin", "Updated Area Risk Level");
    printf("\n [Success] Risk level updated to %s!\n", areaList[idx - 1].riskLevel);
    pauseScreen();
}

void adminAssignTask(void) {
    clearScreen();
    printHeaderBox("[ADMIN] ASSIGN FOGGING / CLEANING TASK", "Dispatch Volunteers");

    taskList[taskCount].id = 101 + taskCount;
    printf(" Target Area / Address: ");
    dngReadText(taskList[taskCount].areaName, 100);

    printf(" Task Type (Fogging Spray / Mosquito Cleaning / Larvicide Drive): ");
    dngReadText(taskList[taskCount].taskType, 40);

    printf(" Assign Volunteer Username: ");
    dngReadText(taskList[taskCount].volunteer, 30);

    strcpy(taskList[taskCount].status, "Pending");
    strcpy(taskList[taskCount].notes, "Awaiting volunteer action");

    taskCount++;
    saveAllFiles();
    logAuditEvent("Admin", "Assigned Dengue Task");

    printf("\n [Success] Task #%d assigned to %s!\n", taskList[taskCount - 1].id, taskList[taskCount - 1].volunteer);
    pauseScreen();
}

void adminManageWarning(void) {
    clearScreen();
    printHeaderBox("[ADMIN] UPDATE CENTRAL WARNING", "Broadcast Alert to Citizens");
    printf(" Current Warning: %s\n\n", centralWarning);
    printf(" Enter New Warning Message: ");
    dngReadText(centralWarning, 200);

    saveAllFiles();
    logAuditEvent("Admin", "Updated Dengue Warning");
    printf("\n [Success] Central warning updated!\n");
    pauseScreen();
}


void adminUpdateTaskStatus(void) {
    clearScreen();
    printHeaderBox("[ADMIN] UPDATE TASK STATUS", "Task Progress Control");
    for (int i = 0; i < taskCount; i++) {
        printf(" ID:%d | %-22s | %-17s | Vol: %-12s | Status: %s\n",
               taskList[i].id, taskList[i].areaName, taskList[i].taskType, taskList[i].volunteer, taskList[i].status);
    }

    printf("\n Enter Task ID to update (0 to back): ");
    int id = dngReadInt();
    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].id == id) {
            printf(" New Status (Pending / In Progress / Completed): ");
            dngReadText(taskList[i].status, 25);
            saveAllFiles();
            logAuditEvent("Admin", "Updated Task Status");
            printf("\n [Success] Task status updated!\n");
            pauseScreen();
            return;
        }
    }
}

void adminAnalytics(void) {
    int totalCases = 0, redZones = 0, pendingWater = 0;
    int genBeds = 0, icuBeds = 0, openSOS = 0, doneFogging = 0;

    for (int i = 0; i < areaCount; i++) {
        totalCases += areaList[i].casesCount;
        if (dngSameText(areaList[i].riskLevel, "High Risk")) redZones++;
    }
    for (int i = 0; i < waterCount; i++) {
        if (dngSameText(waterList[i].status, "Reported")) pendingWater++;
    }
    for (int i = 0; i < hospitalCount; i++) {
        genBeds += hospitalList[i].generalBeds;
        icuBeds += hospitalList[i].icuBeds;
    }
    for (int i = 0; i < sosCount; i++) {
        if (!dngSameText(sosList[i].status, "Fulfilled")) openSOS++;
    }
    for (int i = 0; i < foggingCount; i++) {
        if (dngSameText(foggingList[i].status, "Completed")) doneFogging++;
    }

    clearScreen();
    printHeaderBox("[ADMIN] OUTBREAK ANALYTICS SUMMARY", "System-Wide Live Numbers");
    printf("  1. Total Reported Cases       : %d cases across %d zones\n", totalCases, areaCount);
    printf("  2. High-Risk (Red) Zones      : %d zones\n", redZones);
    printf("  3. Pending Water Reports      : %d unverified (Total: %d)\n", pendingWater, waterCount);
    printf("  4. Available Hospital Beds    : %d General Beds | %d ICU Beds\n", genBeds, icuBeds);
    printf("  5. Open Platelet SOS Requests : %d active requests\n", openSOS);
    printf("  6. Registered Blood Donors    : %d donors\n", donorCount);
    printf("  7. Completed Fogging Drives   : %d out of %d scheduled\n", doneFogging, foggingCount);
    printDivider(70);
    pauseScreen();
}

void adminManageHospitals(void) {
    clearScreen();
    printHeaderBox("[ADMIN] HOSPITAL BED & TEST MANAGER", "Update Beds or Add Hospital");
    for (int i = 0; i < hospitalCount; i++) {
        printf(" ID:%d | %-32s | %-16s | Gen:%-3d | ICU:%-2d | [%s]\n",
               hospitalList[i].id, hospitalList[i].name, hospitalList[i].area,
               hospitalList[i].generalBeds, hospitalList[i].icuBeds, hospitalList[i].bedStatus);
    }
    printDivider(85);
    printf(" [1] Update Bed Availability\n [2] Add New Hospital\n [0] Back\n Enter choice: ");

    int opt = dngReadInt();
    if (opt == 1) {
        printf(" Enter Hospital ID: ");
        int id = dngReadInt();
        for (int i = 0; i < hospitalCount; i++) {
            if (hospitalList[i].id == id) {
                printf(" New General Beds: "); hospitalList[i].generalBeds = dngReadInt();
                printf(" New ICU Beds: "); hospitalList[i].icuBeds = dngReadInt();
                printf(" Bed Status (Available / Limited / Full): ");
                dngReadText(hospitalList[i].bedStatus, 20);
                saveAllFiles();
                logAuditEvent("Admin", "Updated Hospital Beds");
                printf("\n [Success] Hospital beds updated!\n");
                pauseScreen();
                return;
            }
        }
    } else if (opt == 2) {
        hospitalList[hospitalCount].id = hospitalCount + 1;
        printf(" Hospital Name: "); dngReadText(hospitalList[hospitalCount].name, 80);
        printf(" Area: "); dngReadText(hospitalList[hospitalCount].area, 50);
        printf(" General Beds: "); hospitalList[hospitalCount].generalBeds = dngReadInt();
        printf(" ICU Beds: "); hospitalList[hospitalCount].icuBeds = dngReadInt();
        printf(" Status (Available / Limited / Full): "); dngReadText(hospitalList[hospitalCount].bedStatus, 20);
        printf(" NS1/CBC Test Info: "); dngReadText(hospitalList[hospitalCount].testInfo, 60);
        printf(" Hotline: "); dngReadText(hospitalList[hospitalCount].hotline, 25);

        hospitalCount++;
        saveAllFiles();
        logAuditEvent("Admin", "Added New Hospital");
        printf("\n [Success] New hospital added!\n");
        pauseScreen();
    }
}

void adminManageFogging(void) {
    clearScreen();
    printHeaderBox("[ADMIN] FOGGING SCHEDULE PUBLISHER", "Manage Spray Drives");
    for (int i = 0; i < foggingCount; i++) {
        printf(" ID:%d | %-28s | %-21s | %-20s | [%s]\n",
               foggingList[i].id, foggingList[i].area, foggingList[i].date, foggingList[i].team, foggingList[i].status);
    }
    printDivider(85);
    printf(" [1] Publish New Fogging Schedule\n [2] Mark Drive as Completed\n [0] Back\n Enter choice: ");

    int opt = dngReadInt();
    if (opt == 1) {
        foggingList[foggingCount].id = 301 + foggingCount;
        printf(" Ward / Area: "); dngReadText(foggingList[foggingCount].area, 60);
        printf(" Date & Time: "); dngReadText(foggingList[foggingCount].date, 25);
        printf(" Assigned Team: "); dngReadText(foggingList[foggingCount].team, 50);
        printf(" Drive Type (Adulticide Fogging / Larvicide Spray): "); dngReadText(foggingList[foggingCount].driveType, 35);
        strcpy(foggingList[foggingCount].status, "Scheduled");

        foggingCount++;
        saveAllFiles();
        logAuditEvent("Admin", "Published Fogging Schedule");
        printf("\n [Success] Schedule published!\n");
        pauseScreen();
    } else if (opt == 2) {
        printf(" Enter Schedule ID to mark Completed: ");
        int id = dngReadInt();
        for (int i = 0; i < foggingCount; i++) {
            if (foggingList[i].id == id) {
                strcpy(foggingList[i].status, "Completed");
                saveAllFiles();
                logAuditEvent("Admin", "Completed Fogging Drive");
                printf("\n [Success] Marked as Completed!\n");
                pauseScreen();
                return;
            }
        }
    }
}

/* Shared by Admin and Volunteer to match donors to SOS requests */
void coordinatePlateletSOS(const char roleName[]) {
    clearScreen();
    printHeaderBox("PLATELET & BLOOD SOS COORDINATOR", "Match Donors & Fulfill Requests");
    for (int i = 0; i < sosCount; i++) {
        printf(" SOS#%d | %-15s | %-4s (%d bags) | %-24s | Donor: %-20s | [%s]\n",
               sosList[i].sosId, sosList[i].patientName, sosList[i].bloodGroup,
               sosList[i].bagsNeeded, sosList[i].hospitalName, sosList[i].matchedDonor, sosList[i].status);
    }
    printDivider(92);
    printf(" Enter SOS# to update (0 to back): ");
    int id = dngReadInt();

    for (int i = 0; i < sosCount; i++) {
        if (sosList[i].sosId == id) {
            printf("\n Matching Available Donors for %s:\n", sosList[i].bloodGroup);
            for (int d = 0; d < donorCount; d++) {
                if (donorList[d].isAvailable && (dngSameText(donorList[d].bloodGroup, sosList[i].bloodGroup) || dngSameText(donorList[d].bloodGroup, "O-"))) {
                    printf("  -> [%d] %s (%s) | Phone: %s | Area: %s\n",
                           d + 1, donorList[d].fullName, donorList[d].bloodGroup, donorList[d].phone, donorList[d].area);
                }
            }
            printf("\n [1] Assign a Donor from List\n [2] Mark SOS as Fulfilled\n Enter choice: ");
            int act = dngReadInt();
            if (act == 1) {
                printf(" Enter Donor Number (1-%d): ", donorCount);
                int dNum = dngReadInt();
                if (dNum >= 1 && dNum <= donorCount) {
                    sprintf(sosList[i].matchedDonor, "%s (%s)", donorList[dNum - 1].fullName, donorList[dNum - 1].phone);
                    strcpy(sosList[i].status, "Matched");
                    saveAllFiles();
                    logAuditEvent(roleName, "Matched Platelet Donor");
                    printf("\n [Success] Donor matched!\n");
                }
            } else if (act == 2) {
                strcpy(sosList[i].status, "Fulfilled");
                saveAllFiles();
                logAuditEvent(roleName, "Fulfilled Platelet SOS");
                printf("\n [Success] SOS marked as Fulfilled!\n");
            }
            pauseScreen();
            return;
        }
    }
}

/* ---------------- 8. VOLUNTEER FUNCTIONS (Role 3) ---------------- */

void volunteerViewTasks(void) {
    clearScreen();
    printHeaderBox("[VOLUNTEER] ASSIGNED FIELD TASKS", "Fogging & Cleaning Queue");
    for (int i = 0; i < taskCount; i++) {
        printf(" Task #%d | %-22s | %-17s | Vol: %-12s | Status: %s\n",
               taskList[i].id, taskList[i].areaName, taskList[i].taskType, taskList[i].volunteer, taskList[i].status);
    }
    pauseScreen();
}

void volunteerViewAreas(void) {
    clearScreen();
    printHeaderBox("[VOLUNTEER] DENGUE-AFFECTED AREAS", "Outbreak Locations");
    for (int i = 0; i < areaCount; i++) {
        printf(" [%d] %-25s | Cases: %-3d | Risk: %-15s | %s\n",
               areaList[i].id, areaList[i].areaName, areaList[i].casesCount, areaList[i].riskLevel, areaList[i].details);
    }
    pauseScreen();
}

void volunteerUpdateTask(void) {
    clearScreen();
    printHeaderBox("[VOLUNTEER] UPDATE TASK PROGRESS", "Field Status Update");
    for (int i = 0; i < taskCount; i++) {
        printf(" ID:%d | %-24s | %-17s | Current: %s\n", taskList[i].id, taskList[i].areaName, taskList[i].taskType, taskList[i].status);
    }

    printf("\n Enter Task ID (0 to back): ");
    int id = dngReadInt();
    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].id == id) {
            printf(" New Status (In Progress / Completed): ");
            dngReadText(taskList[i].status, 25);
            saveAllFiles();
            logAuditEvent("Volunteer", "Updated Task Status");
            printf("\n [Success] Status updated!\n");
            pauseScreen();
            return;
        }
    }
}

void volunteerCompleteReport(void) {
    clearScreen();
    printHeaderBox("[VOLUNTEER] SUBMIT COMPLETION REPORT", "Close Completed Task");
    printf(" Enter Completed Task ID (0 to back): ");
    int id = dngReadInt();
    if (id <= 0) return;

    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].id == id) {
            printf(" Enter Completion Notes: ");
            dngReadText(taskList[i].notes, 120);
            strcpy(taskList[i].status, "Completed");
            saveAllFiles();
            logAuditEvent("Volunteer", "Submitted Completion Report");
            printf("\n [Success] Completion report saved for Task #%d!\n", id);
            pauseScreen();
            return;
        }
    }
    printf(" Task ID not found.\n");
    pauseScreen();
}

void volunteerVerifyWater(void) {
    clearScreen();
    printHeaderBox("[VOLUNTEER] VERIFY & CLEAR STAGNANT WATER", "Reported -> Sprayed -> Cleared");
    for (int i = 0; i < waterCount; i++) {
        printf(" ID:%d | %-36s | Status: %-9s | Verified: %-12s\n",
               waterList[i].id, waterList[i].location, waterList[i].status, waterList[i].verifiedBy);
    }
    printDivider(85);
    printf(" Enter Water Report ID (0 to back): ");
    int id = dngReadInt();

    for (int i = 0; i < waterCount; i++) {
        if (waterList[i].id == id) {
            printf(" Set Stage: [1] Reported  [2] Sprayed  [3] Cleared : ");
            int st = dngReadInt();
            if (st == 1) strcpy(waterList[i].status, "Reported");
            else if (st == 2) strcpy(waterList[i].status, "Sprayed");
            else if (st == 3) strcpy(waterList[i].status, "Cleared");
            else return;

            strcpy(waterList[i].verifiedBy, "Volunteer");
            saveAllFiles();
            logAuditEvent("Volunteer", "Verified Water Report");
            printf("\n [Success] Report #%d updated to %s!\n", id, waterList[i].status);
            pauseScreen();
            return;
        }
    }
}

/* ---------------- 9. MAIN ROLE ROUTER (PUBLIC ENTRY) ---------------- */

void dengueMenu(int role) {
    int choice;
    loadAllFiles();

    do {
        setUITheme(THEME_DENGUE);
        clearScreen();
        printHeaderBox("DENGUE MANAGEMENT MODULE", "Health, Vector Control, Hospitals & Platelet SOS");

        /* Quick live summary counts */
        int redZones = 0, openSOS = 0, doneTasks = 0;
        for (int i = 0; i < areaCount; i++) if (dngSameText(areaList[i].riskLevel, "High Risk")) redZones++;
        for (int i = 0; i < sosCount; i++) if (!dngSameText(sosList[i].status, "Fulfilled")) openSOS++;
        for (int i = 0; i < taskCount; i++) if (dngSameText(taskList[i].status, "Completed")) doneTasks++;

        printf(" Live Status: Red Zones: %d | Open Platelet SOS: %d | Hospitals: %d | Tasks Done: %d/%d\n",
               redZones, openSOS, hospitalCount, doneTasks, taskCount);

        if (role == 1) {
            /* ADMIN MENU */
            printf(" Role: [ ADMIN ]\n");
            printDivider(70);
            printf(" [1]  View Dengue & Dirty-Water Reports\n");
            printf(" [2]  Manage & Categorize Location Risk Levels\n");
            printf(" [3]  Manage Blood Donor & Platelet Records\n");
            printf(" [4]  Assign Fogging / Cleaning Volunteers\n");
            printf(" [5]  Manage Central Dengue Warning\n");
            printf(" [6]  Update Task Status\n");
            printf(" [7]  Dengue Outbreak Analytics Summary\n");
            printf(" [8]  Hospital Bed, ICU & NS1 Test Manager\n");
            printf(" [9]  Fogging & Larvicide Schedule Publisher\n");
            printf(" [10] Urgent Platelet SOS Request Coordinator\n");
            printf(" [0]  Back to Central Dashboard\n");
            printDivider(70);
            printf(" Enter choice: ");
            choice = dngReadInt();

            switch (choice) {
                case 1: adminViewAllReports(); break;
                case 2: adminCategorizeRisk(); break;
                case 3: bloodDonorMenu(); break;
                case 4: adminAssignTask(); break;
                case 5: adminManageWarning(); break;
                case 6: adminUpdateTaskStatus(); break;
                case 7: adminAnalytics(); break;
                case 8: adminManageHospitals(); break;
                case 9: adminManageFogging(); break;
                case 10: coordinatePlateletSOS("Admin"); break;
                case 0: break;
                default: printf(" Invalid choice.\n"); pauseScreen();
            }

        } else if (role == 3) {
            /* VOLUNTEER MENU */
            printf(" Role: [ VOLUNTEER ]\n");
            printDivider(70);
            printf(" [1] View Assigned Tasks\n");
            printf(" [2] View Dengue-Affected Location Reports\n");
            printf(" [3] Update Cleaning / Fogging Status\n");
            printf(" [4] View & Search Blood Donor Records\n");
            printf(" [5] Submit Task Completion Report\n");
            printf(" [6] Verify & Clear Dirty-Water Reports\n");
            printf(" [7] Coordinate Urgent Platelet SOS Requests\n");
            printf(" [8] View Hospital Beds & Test Directory\n");
            printf(" [0] Back to Central Dashboard\n");
            printDivider(70);
            printf(" Enter choice: ");
            choice = dngReadInt();

            switch (choice) {
                case 1: volunteerViewTasks(); break;
                case 2: volunteerViewAreas(); break;
                case 3: volunteerUpdateTask(); break;
                case 4: bloodDonorMenu(); break;
                case 5: volunteerCompleteReport(); break;
                case 6: volunteerVerifyWater(); break;
                case 7: coordinatePlateletSOS("Volunteer"); break;
                case 8: viewHospitals(); break;
                case 0: break;
                default: printf(" Invalid choice.\n"); pauseScreen();
            }

        } else {
            /* CITIZEN / PATIENT MENU (Role 2) */
            printf(" Role: [ CITIZEN / PATIENT ]\n");
            printDivider(70);
            printf(" [1]  Smart Symptom Checker\n");
            printf(" [2]  Basic Dengue Symptom Information\n");
            printf(" [3]  Report Dirty or Stagnant Water\n");
            printf(" [4]  Report Dengue-Affected Location\n");
            printf(" [5]  Search & Register Blood Donors\n");
            printf(" [6]  View Dengue Awareness Messages\n");
            printf(" [7]  Live Dengue Hotspot & Fogging Schedule\n");
            printf(" [8]  Dengue Hospital, ICU & NS1 Test Directory\n");
            printf(" [9]  Emergency Blood & Platelet SOS Board\n");
            printf(" [10] Platelet & Fever-Day Risk Monitor\n");
            printf(" [0]  Back to Central Dashboard\n");
            printDivider(70);
            printf(" Enter choice: ");
            choice = dngReadInt();

            switch (choice) {
                case 1: citizenSymptomChecker(); break;
                case 2: citizenSymptomInfo(); break;
                case 3: citizenReportWater(); break;
                case 4: citizenReportArea(); break;
                case 5: bloodDonorMenu(); break;
                case 6: citizenAwareness(); break;
                case 7: viewHotspotsAndFogging(); break;
                case 8: viewHospitals(); break;
                case 9: citizenPlateletSOS(); break;
                case 10: citizenFeverMonitor(); break;
                case 0: break;
                default: printf(" Invalid choice.\n"); pauseScreen();
            }
        }
    } while (choice != 0);

    setUITheme(THEME_MAIN);
}

void dengueMenuUser(struct User *currentUser) {
    if (currentUser != NULL) {
        dengueMenu(currentUser->role);
    }
}
/* ---------------- 10. USER FEEDBACK SYSTEM ---------------- */
int isFeatureEnabled(const char key[]);

void manageFeedback(char username[], int role) {
    if (role != 1 && !isFeatureEnabled("feedback_feature")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: Feedback system is currently disabled by Admin.%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    if (role == 1) {
        printHeaderBox("[ADMIN] USER FEEDBACK & SUGGESTION LOGS", "");
        FILE *fp = fopen("feedback.txt", "r");
        char user[30], msg[150];
        int count = 0;

        if (fp != NULL) {
            while (fscanf(fp, " %29[^,],%149[^\n]\n", user, msg) == 2) {
                count++;
                printf(" %s%d.%s [%s%s%s]: %s\n",
                       CLR_CYAN, count, CLR_RESET,
                       CLR_BRIGHT_YELLOW, user, CLR_RESET, msg);
            }
            fclose(fp);
        }
        if (count == 0) {
            printf("\n %s[Info]: No feedback submitted yet.%s\n", CLR_YELLOW, CLR_RESET);
        }
        pauseScreen();
    } else {
        char msg[150];
        printHeaderBox("SUBMIT FEEDBACK OR SUGGESTION",
                       "Help Us Improve SDRM Disaster Response");
        printf(" Enter your feedback: ");
        if (scanf(" %149[^\n]", msg) != 1) msg[0] = '\0';
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (msg[0] == '\0') {
            printf("\n%s[Cancelled]: Feedback cannot be empty!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }
        for (int i = 0; msg[i] != '\0'; i++) {
            if (msg[i] == ',') msg[i] = ' ';
        }

        FILE *fp = fopen("feedback.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "%s,%s\n", username, msg);
            fclose(fp);
            logAuditEvent(username, "Submitted User Feedback");
            printf("\n%s[Success]: Feedback recorded. Thank you!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        }
        pauseScreen();
    }
}


#endif /* FATIHA_H */
