#ifndef VOLUNTEER_H
#define VOLUNTEER_H

/* =========================================================================
   VOLUNTEER MODULE: ALL-DISASTER VOLUNTEER HUB
   Roles: 1 = Admin | 2 = Citizen | 3 = Volunteer
   ========================================================================= */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* ---------------- 1. BASIC INPUT HELPERS ---------------- */

/* Clears leftover Enter keys from keyboard buffer */
void volClearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* Safely reads an integer */
int volReadInt(void) {
    int num;
    if (scanf("%d", &num) != 1) {
        volClearBuffer();
        return -1;
    }
    volClearBuffer();
    return num;
}

/* Safely reads a full line of text (with spaces) */
void volReadText(char text[], int maxLen) {
    if (fgets(text, maxLen, stdin) != NULL) {
        int len = strlen(text);
        if (len > 0 && text[len - 1] == '\n') {
            text[len - 1] = '\0';
        } else {
            volClearBuffer();
        }
        /* Replace '|' with '/' so it never breaks our text file format */
        for (int i = 0; text[i] != '\0'; i++) {
            if (text[i] == '|') text[i] = '/';
        }
    } else {
        text[0] = '\0';
    }
}

/* Compares two strings ignoring uppercase/lowercase */
int volSameText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i])) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

/* ---------------- 2. DATA STRUCTURES (STRUCTS) ---------------- */

#define VOL_MAX 150

struct VolProfile {
    int volunteerID;
    char username[30];
    char name[50];
    char phone[20];
    char assignedZone[40];
    char specialty[30];
    char skills[100];
    char availability[20];
    char approvalStatus[25];
    int missionsCompleted;
};

struct VolMission {
    int taskID;
    char disasterType[30];
    char priority[15];
    char location[80];
    char description[120];
    char assignedTo[30];
    char status[20];
};

struct VolMissingPerson {
    int reportID;
    char disasterType[30];
    char personName[50];
    int age;
    char lastSeenLocation[80];
    char status[30];
};

struct VolReliefRecord {
    int logID;
    char volunteerUser[30];
    char disasterType[30];
    char area[80];
    char itemsDistributed[120];
    int familiesServed;
};

struct VolBackupRequest {
    int reqID;
    char volunteerUser[30];
    char disasterType[30];
    char location[80];
    char urgency[20];
    char reason[120];
    char dispatchStatus[25];
};

struct VolTraining {
    int courseID;
    char title[60];
    char category[25];
    char duration[20];
    char status[20];
};

struct VolDirtyWater {
    int reportID;
    char reportedBy[30];
    char disasterContext[25];
    char wardOrZone[40];
    char location[80];
    char description[100];
    char verifiedBy[30];
    char status[20];
};

struct VolPlateletSOS {
    int sosID;
    char disasterType[25];
    char patientName[50];
    char bloodGroup[10];
    int unitsNeeded;
    char hospital[80];
    char contactPhone[20];
    char assignedDonor[50];
    char donorPhone[20];
    char status[25];
};

struct VolDonor {
    int donorID;
    char name[50];
    char bloodGroup[10];
    char area[50];
    char phone[20];
    int available;
};

struct VolSurveyLog {
    int entryID;
    char volunteerUser[30];
    char disasterType[25];
    char logType[30];
    char wardOrZone[40];
    char location[80];
    char details[120];
    char severity[20];
    char actionTaken[60];
};

/* ---------------- 3. DEFAULT PRE-LOADED DATA ---------------- */

struct VolProfile volProfiles[VOL_MAX] = {
    {1001, "volunteer_01", "Tanvir Ahmed", "01711-223344", "Sylhet Sadar", "All-Disaster", "First Aid, Boat Rescue, Fogging", "Available", "Approved", 14},
    {1002, "sadia_vol", "Sadia Islam", "01819-556677", "Chawkbazar", "Medical & Fire", "Medical Triage, Fire Evacuation, Relief", "On Mission", "Approved", 11},
    {1003, "rafi_citizen", "Rafiul Hasan", "01622-889900", "Mirpur-10", "Flood & Dengue", "Swimming, Crowd Control, Survey", "Available", "Pending Approval", 0}
};
int volProfileCount = 3;

struct VolMission volMissions[VOL_MAX] = {
    {201, "Flood", "Critical", "Sylhet Sadar Ward 4", "Evacuate stranded families near Surma river bank", "volunteer_01", "Assigned"},
    {202, "Dengue", "High", "Mirpur Sector 10", "Larvicide fogging spray & stagnant drain cleanup", "volunteer_01", "In Progress"},
    {203, "Fire", "Critical", "Chawkbazar Market Lane", "Assist Fire Service 16163 & secure evacuation perimeter", "sadia_vol", "Pending"},
    {204, "Cyclone", "High", "Coxs Bazar Coastal Zone", "Guide residents to cyclone shelter & distribute saline", "volunteer_01", "Assigned"}
};
int volMissionCount = 4;

struct VolMissingPerson volMissingList[VOL_MAX] = {
    {301, "Flood", "Abdul Karim", 62, "Sunamganj Bazar Road", "Missing"},
    {302, "Fire", "Nusrat Jahan", 24, "Chawkbazar Building 3, 2nd Floor", "Trapped"},
    {303, "Cyclone", "Faruk Hossain", 45, "Moheshkhali Jetty Ghat", "Missing"}
};
int volMissingCount = 3;

struct VolReliefRecord volReliefLogs[VOL_MAX] = {
    {501, "volunteer_01", "Flood", "Sylhet Ward 4 Shelter", "100L Clean Water, 40 Dry Food Packs, Oral Saline", 40},
    {502, "sadia_vol", "Fire", "Chawkbazar Relief Camp", "25 Burn First-Aid Kits, 60 Water Bottles, Blankets", 25}
};
int volReliefCount = 2;

struct VolBackupRequest volBackups[VOL_MAX] = {
    {701, "sadia_vol", "Fire", "Chawkbazar Market Lane", "Critical", "Need 2 extra ambulances & WASA water tanker", "Open"},
    {702, "volunteer_01", "Flood", "Sylhet Ward 4", "High", "Need 2 engine boats for elderly evacuation", "Open"}
};
int volBackupCount = 2;

struct VolTraining volTrainings[20] = {
    {401, "Swift-Water Flood Rescue & Boat Handling", "Flood", "3 Days", "Completed"},
    {402, "Aedes Larvae Control & Safe Fogging Operation", "Dengue", "1 Day", "Available"},
    {403, "Structural Fire Evacuation & Burn First Aid", "Fire", "2 Days", "Available"},
    {404, "Emergency CPR, Platelet Triage & Trauma Care", "First Aid", "2 Days", "Enrolled"},
    {405, "Multi-Disaster Rapid Response & Shelter Ops", "All-Hazard", "3 Days", "Available"}
};
int volTrainingCount = 5;

struct VolDirtyWater volWaterReports[VOL_MAX] = {
    {801, "rafi_citizen", "Dengue", "Mirpur-10", "Road 4, Behind Primary School", "Clogged drain & stagnant rainwater with larvae", "Unassigned", "Reported"},
    {802, "citizen_09", "Dengue", "Uttara-7", "Sector 7, Park Lane Alley", "Discarded tires & plastic drums holding rainwater", "volunteer_01", "Sprayed"},
    {803, "faisal_bd", "Post-Flood", "Sylhet-3", "Station Road Lowland Alley", "Receding floodwater pool contaminated with waste", "Unassigned", "Reported"}
};
int volWaterCount = 3;

struct VolPlateletSOS volPlateletSOS[VOL_MAX] = {
    {901, "Dengue", "Tariqul Islam", "B+", 2, "Dhaka Medical College Hospital", "01712-998877", "None", "N/A", "Pending"},
    {902, "Fire Burn", "Farhana Akter", "O+", 1, "Sheikh Hasina Burn & Plastic Surgery Inst.", "01815-443322", "Nayeem Hasan", "01711-101010", "Donor Assigned"},
    {903, "Flood Trauma", "Mehedi Hasan", "A+", 2, "Sylhet MAG Osmani Medical College", "01911-665544", "None", "N/A", "Pending"}
};
int volPlateletCount = 3;

struct VolDonor volDonors[VOL_MAX] = {
    {1, "Nayeem Hasan", "O+", "Dhanmondi", "01711-101010", 0},
    {2, "Mahmudul Hasan", "B+", "Mirpur-10", "01812-202020", 1},
    {3, "Sadia Afrin", "B+", "Uttara", "01913-303030", 1},
    {4, "Kamrul Ahsan", "A+", "Sylhet Sadar", "01614-404040", 1},
    {5, "Tanjila Rahman", "AB+", "Banani", "01515-505050", 1},
    {6, "Rashedul Karim", "O-", "Mohammadpur", "01716-606060", 1}
};
int volDonorCount = 6;

struct VolSurveyLog volSurveys[VOL_MAX] = {
    {601, "volunteer_01", "Dengue", "Breeding Spot", "Mirpur-10", "Block C, House 14 Rooftop", "Uncovered water tank with active Aedes larvae", "High", "Applied larvicide & warned owner"},
    {602, "sadia_vol", "Dengue", "Dengue Case", "Chawkbazar", "Lane 2, House 8", "Patient (Age 29) high fever 4 days, NS1 positive", "Critical", "Referred to hospital & flagged platelet need"},
    {603, "volunteer_01", "Flood", "Flood Hazard", "Sylhet-4", "Surma Embankment North", "Water level rising 1.5 ft near school shelter", "High", "Placed sandbags & alerted shelter team"}
};
int volSurveyCount = 3;

int volDataInitialized = 0;

/* Helper to let user pick a disaster category */
void volChooseDisaster(char dest[], int maxLen) {
    printf(" Select Disaster Type:\n");
    printf("   [1] Flood   [2] Dengue   [3] Fire\n");
    printf("   [4] Cyclone [5] Pandemic [6] Custom\n");
    printf(" Enter choice (1-6): ");

    int opt = volReadInt();
    if (opt == 1) strcpy(dest, "Flood");
    else if (opt == 2) strcpy(dest, "Dengue");
    else if (opt == 3) strcpy(dest, "Fire");
    else if (opt == 4) strcpy(dest, "Cyclone");
    else if (opt == 5) strcpy(dest, "Pandemic");
    else if (opt == 6) {
        printf(" Enter Disaster Name: ");
        volReadText(dest, maxLen);
        if (strlen(dest) == 0) strcpy(dest, "General");
    } else {
        strcpy(dest, "General");
    }
}

/* ---------------- 4. SAVING & LOADING FILES ---------------- */

void volSaveAllFiles(void) {
    FILE *fp;

    fp = fopen("sdrm_vol_profiles.txt", "w");
    if (fp) {
        for (int i = 0; i < volProfileCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s|%s|%s|%s|%d\n", volProfiles[i].volunteerID, volProfiles[i].username, volProfiles[i].name, volProfiles[i].phone, volProfiles[i].assignedZone, volProfiles[i].specialty, volProfiles[i].skills, volProfiles[i].availability, volProfiles[i].approvalStatus, volProfiles[i].missionsCompleted);
        fclose(fp);
    }

    fp = fopen("sdrm_vol_missions.txt", "w");
    if (fp) {
        for (int i = 0; i < volMissionCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s|%s\n", volMissions[i].taskID, volMissions[i].disasterType, volMissions[i].priority, volMissions[i].location, volMissions[i].description, volMissions[i].assignedTo, volMissions[i].status);
        fclose(fp);
    }

    fp = fopen("sdrm_vol_water.txt", "w");
    if (fp) {
        for (int i = 0; i < volWaterCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s|%s|%s\n", volWaterReports[i].reportID, volWaterReports[i].reportedBy, volWaterReports[i].disasterContext, volWaterReports[i].wardOrZone, volWaterReports[i].location, volWaterReports[i].description, volWaterReports[i].verifiedBy, volWaterReports[i].status);
        fclose(fp);
    }

    fp = fopen("sdrm_vol_platelet.txt", "w");
    if (fp) {
        for (int i = 0; i < volPlateletCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%d|%s|%s|%s|%s|%s\n", volPlateletSOS[i].sosID, volPlateletSOS[i].disasterType, volPlateletSOS[i].patientName, volPlateletSOS[i].bloodGroup, volPlateletSOS[i].unitsNeeded, volPlateletSOS[i].hospital, volPlateletSOS[i].contactPhone, volPlateletSOS[i].assignedDonor, volPlateletSOS[i].donorPhone, volPlateletSOS[i].status);
        fclose(fp);
    }

    fp = fopen("sdrm_vol_surveys.txt", "w");
    if (fp) {
        for (int i = 0; i < volSurveyCount; i++)
            fprintf(fp, "%d|%s|%s|%s|%s|%s|%s|%s|%s\n", volSurveys[i].entryID, volSurveys[i].volunteerUser, volSurveys[i].disasterType, volSurveys[i].logType, volSurveys[i].wardOrZone, volSurveys[i].location, volSurveys[i].details, volSurveys[i].severity, volSurveys[i].actionTaken);
        fclose(fp);
    }
}

void volLoadAllFiles(void) {
    if (volDataInitialized == 1) return;
    volDataInitialized = 1;

    FILE *fp;
    char line[512];

    /* 1. Load Profiles */
    fp = fopen("sdrm_vol_profiles.txt", "r");
    if (fp) {
        int i = 0;
        while (i < VOL_MAX && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; volProfiles[i].volunteerID = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].username, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].name, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].phone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].assignedZone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].specialty, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].skills, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].availability, p);
            p = strtok(NULL, "|"); if (p) strcpy(volProfiles[i].approvalStatus, p);
            p = strtok(NULL, "|"); if (p) volProfiles[i].missionsCompleted = atoi(p);
            i++;
        }
        if (i > 0) volProfileCount = i;
        fclose(fp);
    }

    /* 2. Load Missions */
    fp = fopen("sdrm_vol_missions.txt", "r");
    if (fp) {
        int i = 0;
        while (i < VOL_MAX && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; volMissions[i].taskID = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].disasterType, p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].priority, p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].location, p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].description, p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].assignedTo, p);
            p = strtok(NULL, "|"); if (p) strcpy(volMissions[i].status, p);
            i++;
        }
        if (i > 0) volMissionCount = i;
        fclose(fp);
    }

    /* 3. Load Water Reports */
    fp = fopen("sdrm_vol_water.txt", "r");
    if (fp) {
        int i = 0;
        while (i < VOL_MAX && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; volWaterReports[i].reportID = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].reportedBy, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].disasterContext, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].wardOrZone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].location, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].description, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].verifiedBy, p);
            p = strtok(NULL, "|"); if (p) strcpy(volWaterReports[i].status, p);
            i++;
        }
        if (i > 0) volWaterCount = i;
        fclose(fp);
    }

    /* 4. Load Platelet SOS */
    fp = fopen("sdrm_vol_platelet.txt", "r");
    if (fp) {
        int i = 0;
        while (i < VOL_MAX && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; volPlateletSOS[i].sosID = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].disasterType, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].patientName, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].bloodGroup, p);
            p = strtok(NULL, "|"); if (p) volPlateletSOS[i].unitsNeeded = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].hospital, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].contactPhone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].assignedDonor, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].donorPhone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volPlateletSOS[i].status, p);
            i++;
        }
        if (i > 0) volPlateletCount = i;
        fclose(fp);
    }

    /* 5. Load Field Surveys */
    fp = fopen("sdrm_vol_surveys.txt", "r");
    if (fp) {
        int i = 0;
        while (i < VOL_MAX && fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\r\n")] = '\0';
            char *p = strtok(line, "|"); if (!p) continue; volSurveys[i].entryID = atoi(p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].volunteerUser, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].disasterType, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].logType, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].wardOrZone, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].location, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].details, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].severity, p);
            p = strtok(NULL, "|"); if (p) strcpy(volSurveys[i].actionTaken, p);
            i++;
        }
        if (i > 0) volSurveyCount = i;
        fclose(fp);
    }

    volSaveAllFiles(); /* Ensures files exist on disk */
}

/* Append-only text logs for relief, reports, and training */
void volAppendLog(const char fileName[], const char text[]) {
    FILE *fp = fopen(fileName, "a");
    if (fp != NULL) {
        fprintf(fp, "%s\n", text);
        fclose(fp);
    }
}

/* ---------------- 5. CITIZEN PORTAL (Role 2) ---------------- */

void volCitizenApply(struct User *currentUser) {
    clearScreen();
    printHeaderBox("VOLUNTEER REGISTRATION APPLICATION", "Join Field Rescue Teams");

    for (int i = 0; i < volProfileCount; i++) {
        if (volSameText(volProfiles[i].username, currentUser->username)) {
            printf(" [Info] You already submitted an application!\n");
            printf("   Application ID : %d\n", volProfiles[i].volunteerID);
            printf("   Assigned Zone  : %s\n", volProfiles[i].assignedZone);
            printf("   Specialty      : %s\n", volProfiles[i].specialty);
            printf("   Current Status : %s\n", volProfiles[i].approvalStatus);
            pauseScreen();
            return;
        }
    }

    volProfiles[volProfileCount].volunteerID = 1001 + volProfileCount;
    strcpy(volProfiles[volProfileCount].username, currentUser->username);

    printf(" Step 1 - Full Name [%s]: ", currentUser->fullName);
    volReadText(volProfiles[volProfileCount].name, 50);
    if (strlen(volProfiles[volProfileCount].name) == 0) strcpy(volProfiles[volProfileCount].name, currentUser->fullName);

    printf(" Step 2 - Contact Phone [%s]: ", currentUser->phone);
    volReadText(volProfiles[volProfileCount].phone, 20);
    if (strlen(volProfiles[volProfileCount].phone) == 0) strcpy(volProfiles[volProfileCount].phone, currentUser->phone);

    printf(" Step 3 - Preferred District / Ward Zone: ");
    volReadText(volProfiles[volProfileCount].assignedZone, 40);

    printf(" Step 4 - Primary Team (All-Disaster / Flood / Dengue / Fire / Medical): ");
    volReadText(volProfiles[volProfileCount].specialty, 30);

    printf(" Step 5 - Skills (Swimming, First Aid, Fogging, Boat Rescue, Fire): ");
    volReadText(volProfiles[volProfileCount].skills, 100);

    strcpy(volProfiles[volProfileCount].availability, "Available");
    strcpy(volProfiles[volProfileCount].approvalStatus, "Pending Approval");
    volProfiles[volProfileCount].missionsCompleted = 0;

    volProfileCount++;
    volSaveAllFiles();
    logAuditEvent(currentUser->username, "Applied to be Volunteer");

    printf("\n [Success] Application #%d submitted for Admin review!\n", volProfiles[volProfileCount - 1].volunteerID);
    pauseScreen();
}

void volCitizenReportWater(struct User *currentUser) {
    clearScreen();
    printHeaderBox("REPORT DIRTY / STAGNANT WATER", "Dengue, Post-Flood & Urban Waterlogging");

    volWaterReports[volWaterCount].reportID = 801 + volWaterCount;
    strcpy(volWaterReports[volWaterCount].reportedBy, currentUser->username);

    printf(" Context (1. Dengue Breeding  2. Post-Flood Water  3. Urban Waterlogging): ");
    int ctx = volReadInt();
    if (ctx == 1) strcpy(volWaterReports[volWaterCount].disasterContext, "Dengue");
    else if (ctx == 2) strcpy(volWaterReports[volWaterCount].disasterContext, "Post-Flood");
    else strcpy(volWaterReports[volWaterCount].disasterContext, "Waterlogging");

    printf(" Ward / Zone (e.g., Mirpur-10, Sylhet-4): ");
    volReadText(volWaterReports[volWaterCount].wardOrZone, 40);

    printf(" Exact Street / Landmark Location: ");
    volReadText(volWaterReports[volWaterCount].location, 80);

    printf(" Condition (e.g., Clogged drain, Flooded alley): ");
    volReadText(volWaterReports[volWaterCount].description, 100);

    strcpy(volWaterReports[volWaterCount].verifiedBy, "Unassigned");
    strcpy(volWaterReports[volWaterCount].status, "Reported");

    volWaterCount++;
    volSaveAllFiles();
    logAuditEvent(currentUser->username, "Reported Water Hazard");

    printf("\n [Success] Water Report #%d submitted!\n", volWaterReports[volWaterCount - 1].reportID);
    pauseScreen();
}

void volCitizenRequestPlatelet(struct User *currentUser) {
    clearScreen();
    printHeaderBox("SUBMIT EMERGENCY PLATELET / BLOOD SOS", "Rapid Donor Coordination");

    volPlateletSOS[volPlateletCount].sosID = 901 + volPlateletCount;
    volChooseDisaster(volPlateletSOS[volPlateletCount].disasterType, 25);

    printf(" Patient Full Name: ");
    volReadText(volPlateletSOS[volPlateletCount].patientName, 50);

    printf(" Required Blood Group (e.g., B+, O+, A-): ");
    volReadText(volPlateletSOS[volPlateletCount].bloodGroup, 10);

    printf(" Units / Bags Needed: ");
    int u = volReadInt();
    volPlateletSOS[volPlateletCount].unitsNeeded = (u > 0) ? u : 1;

    printf(" Hospital Name & Ward: ");
    volReadText(volPlateletSOS[volPlateletCount].hospital, 80);

    printf(" Attendant Phone Number [%s]: ", currentUser->phone);
    volReadText(volPlateletSOS[volPlateletCount].contactPhone, 20);
    if (strlen(volPlateletSOS[volPlateletCount].contactPhone) == 0) {
        strcpy(volPlateletSOS[volPlateletCount].contactPhone, currentUser->phone);
    }

    strcpy(volPlateletSOS[volPlateletCount].assignedDonor, "None");
    strcpy(volPlateletSOS[volPlateletCount].donorPhone, "N/A");
    strcpy(volPlateletSOS[volPlateletCount].status, "Pending");

    volPlateletCount++;
    volSaveAllFiles();
    logAuditEvent(currentUser->username, "Submitted Platelet SOS");

    printf("\n [Success] SOS #%d is now live for volunteers!\n", volPlateletSOS[volPlateletCount - 1].sosID);
    pauseScreen();
}

void volCitizenPortal(struct User *currentUser) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("PUBLIC VOLUNTEER & COMMUNITY PORTAL", "Citizen Applications, Water Hazards & Platelet SOS");
        printf(" Welcome: %s (Citizen Account)\n", currentUser->fullName);
        printDivider(70);
        printf(" [1] Apply to Become a Registered Volunteer\n");
        printf(" [2] Check My Volunteer Application Status\n");
        printf(" [3] Report Dirty / Stagnant Water Hazard\n");
        printf(" [4] Track Dirty-Water Cleanup Status (Reported -> Cleared)\n");
        printf(" [5] Request Emergency Platelet / Blood Donor SOS\n");
        printf(" [6] View Public Volunteer Guidelines & Program Info\n");
        printf(" [0] Back to Central Dashboard\n");
        printDivider(70);
        printf(" Enter choice: ");

        choice = volReadInt();
        if (choice == 1) {
            volCitizenApply(currentUser);
        } else if (choice == 2) {
            clearScreen();
            printHeaderBox("MY VOLUNTEER APPLICATION STATUS", "Approval Check");
            int found = 0;
            for (int i = 0; i < volProfileCount; i++) {
                if (volSameText(volProfiles[i].username, currentUser->username)) {
                    printf(" ID: %d | Name: %s | Zone: %s | Team: %s | Status: %s\n",
                           volProfiles[i].volunteerID, volProfiles[i].name, volProfiles[i].assignedZone,
                           volProfiles[i].specialty, volProfiles[i].approvalStatus);
                    found = 1;
                }
            }
            if (found == 0) printf(" No application found yet. Select Option [1] to apply.\n");
            pauseScreen();
        } else if (choice == 3) {
            volCitizenReportWater(currentUser);
        } else if (choice == 4) {
            clearScreen();
            printHeaderBox("STAGNANT WATER CLEANUP TRACKER", "Reported -> Sprayed -> Cleared");
            for (int i = 0; i < volWaterCount; i++) {
                printf(" #%d | [%-10s | %-10s] %-24s | Status: %-8s | By: %s\n",
                       volWaterReports[i].reportID, volWaterReports[i].disasterContext, volWaterReports[i].wardOrZone,
                       volWaterReports[i].location, volWaterReports[i].status, volWaterReports[i].verifiedBy);
            }
            pauseScreen();
        } else if (choice == 5) {
            volCitizenRequestPlatelet(currentUser);
        } else if (choice == 6) {
            clearScreen();
            printHeaderBox("VOLUNTEER PROGRAM INFORMATION", "Multi-Disaster Community Response");
            printf("  - Registered volunteers help across Flood, Dengue, Fire, Cyclone & Medical ops.\n");
            printf("  - Approved volunteers receive free training in Boat Rescue & First Aid.\n");
            printf("  - Volunteers verify dirty-water reports, coordinate platelets, and log surveys.\n");
            pauseScreen();
        }
    } while (choice != 0);
}

/* ---------------- 6. ADMIN PORTAL (Role 1) ---------------- */

void volAdminReviewProfiles(void) {
    clearScreen();
    printHeaderBox("[ADMIN] VOLUNTEER APPLICATIONS & ROSTER", "Approve or Suspend Volunteers");
    printf(" %-5s | %-13s | %-16s | %-12s | %-13s | %-10s | %-16s\n", "ID", "Username", "Full Name", "Zone", "Specialty", "Duty", "Status");
    printDivider(94);

    for (int i = 0; i < volProfileCount; i++) {
        printf(" %-5d | %-13s | %-16s | %-12s | %-13s | %-10s | %-16s\n",
               volProfiles[i].volunteerID, volProfiles[i].username, volProfiles[i].name,
               volProfiles[i].assignedZone, volProfiles[i].specialty,
               volProfiles[i].availability, volProfiles[i].approvalStatus);
    }

    printf("\n Enter Volunteer ID to Approve/Manage (0 to back): ");
    int id = volReadInt();
    for (int i = 0; i < volProfileCount; i++) {
        if (volProfiles[i].volunteerID == id) {
            printf(" [1] Approve Volunteer   [2] Suspend Volunteer: ");
            int act = volReadInt();
            if (act == 1) strcpy(volProfiles[i].approvalStatus, "Approved");
            else if (act == 2) strcpy(volProfiles[i].approvalStatus, "Suspended");
            else return;

            volSaveAllFiles();
            logAuditEvent("Admin", "Updated Volunteer Status");
            printf("\n [Success] Volunteer updated to '%s'!\n", volProfiles[i].approvalStatus);
            pauseScreen();
            return;
        }
    }
}

void volAdminAssignMission(void) {
    clearScreen();
    printHeaderBox("[ADMIN] ASSIGN NEW FIELD MISSION", "Deploy Approved Volunteers");
    printf(" Approved Volunteers:\n");
    for (int i = 0; i < volProfileCount; i++) {
        if (strcmp(volProfiles[i].approvalStatus, "Approved") == 0) {
            printf("  - %-13s (%s | Zone: %s | Team: %s)\n",
                   volProfiles[i].username, volProfiles[i].name, volProfiles[i].assignedZone, volProfiles[i].specialty);
        }
    }
    printDivider(70);

    volMissions[volMissionCount].taskID = 201 + volMissionCount;
    volChooseDisaster(volMissions[volMissionCount].disasterType, 30);

    printf(" Priority (Critical / High / Normal): ");
    volReadText(volMissions[volMissionCount].priority, 15);

    printf(" Target Location: ");
    volReadText(volMissions[volMissionCount].location, 80);

    printf(" Mission Instructions: ");
    volReadText(volMissions[volMissionCount].description, 120);

    printf(" Assign to Volunteer Username (e.g., volunteer_01): ");
    volReadText(volMissions[volMissionCount].assignedTo, 30);

    strcpy(volMissions[volMissionCount].status, "Assigned");
    volMissionCount++;
    volSaveAllFiles();
    logAuditEvent("Admin", "Assigned Field Mission");

    printf("\n [Success] Mission #%d assigned to %s!\n", volMissions[volMissionCount - 1].taskID, volMissions[volMissionCount - 1].assignedTo);
    pauseScreen();
}

void volAdminReportsAndBackups(void) {
    clearScreen();
    printHeaderBox("[ADMIN] RELIEF LOGS & BACKUP REQUESTS", "Field Logistics & Urgent Support");

    printf(" --- RELIEF DISTRIBUTION LOGS (%d) ---\n", volReliefCount);
    for (int i = 0; i < volReliefCount; i++) {
        printf(" Log#%d | [%-8s] Vol: %-12s | Area: %-18s | Families: %-3d | %s\n",
               volReliefLogs[i].logID, volReliefLogs[i].disasterType, volReliefLogs[i].volunteerUser,
               volReliefLogs[i].area, volReliefLogs[i].familiesServed, volReliefLogs[i].itemsDistributed);
    }

    printf("\n --- EMERGENCY BACKUP REQUESTS (%d) ---\n", volBackupCount);
    for (int i = 0; i < volBackupCount; i++) {
        printf(" Req#%d | [%-8s] %-18s | %-8s | %-10s | By: %-11s | %s\n",
               volBackups[i].reqID, volBackups[i].disasterType, volBackups[i].location,
               volBackups[i].urgency, volBackups[i].dispatchStatus, volBackups[i].volunteerUser, volBackups[i].reason);
    }

    printDivider(85);
    printf(" Enter Backup Req# to mark 'Dispatched' (0 to back): ");
    int id = volReadInt();
    for (int i = 0; i < volBackupCount; i++) {
        if (volBackups[i].reqID == id) {
            strcpy(volBackups[i].dispatchStatus, "Dispatched");
            logAuditEvent("Admin", "Dispatched Emergency Backup");
            printf("\n [Success] Backup Req#%d marked as Dispatched!\n", id);
            pauseScreen();
            return;
        }
    }
}

void volAdminFieldAnalytics(void) {
    int reported = 0, sprayed = 0, cleared = 0;
    for (int i = 0; i < volWaterCount; i++) {
        if (volSameText(volWaterReports[i].status, "Reported")) reported++;
        else if (volSameText(volWaterReports[i].status, "Sprayed")) sprayed++;
        else if (volSameText(volWaterReports[i].status, "Cleared")) cleared++;
    }

    clearScreen();
    printHeaderBox("[ADMIN] FIELD SURVEY, WATER & PLATELET MONITOR", "Ground Operations Summary");
    printf(" DIRTY-WATER SUMMARY: Total: %d | Reported: %d | Sprayed: %d | Cleared: %d\n", volWaterCount, reported, sprayed, cleared);
    printDivider(90);
    for (int i = 0; i < volWaterCount; i++) {
        printf(" Water#%d | [%-10s | %-10s] %-24s | %-8s | By: %s\n",
               volWaterReports[i].reportID, volWaterReports[i].disasterContext, volWaterReports[i].wardOrZone,
               volWaterReports[i].location, volWaterReports[i].status, volWaterReports[i].verifiedBy);
    }

    printf("\n --- PLATELET & BLOOD SOS (%d) ---\n", volPlateletCount);
    for (int i = 0; i < volPlateletCount; i++) {
        printf(" SOS#%d | [%-11s] %-15s (%s, %d bags) | %-22s | Donor: %-13s | [%s]\n",
               volPlateletSOS[i].sosID, volPlateletSOS[i].disasterType, volPlateletSOS[i].patientName,
               volPlateletSOS[i].bloodGroup, volPlateletSOS[i].unitsNeeded, volPlateletSOS[i].hospital,
               volPlateletSOS[i].assignedDonor, volPlateletSOS[i].status);
    }

    printf("\n --- FIELD SURVEY LOGS (%d) ---\n", volSurveyCount);
    for (int i = 0; i < volSurveyCount; i++) {
        printf(" Entry#%d | [%-7s | %-13s] %-10s | Risk: %-8s | %s\n",
               volSurveys[i].entryID, volSurveys[i].disasterType, volSurveys[i].logType,
               volSurveys[i].wardOrZone, volSurveys[i].severity, volSurveys[i].details);
    }
    pauseScreen();
}

void volAdminPortal(void) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("[ADMIN] VOLUNTEER COMMAND & CONTROL", "Force Dispatch, Approvals & Analytics");

        int doneM = 0, pendingApps = 0;
        for (int i = 0; i < volMissionCount; i++) if (volSameText(volMissions[i].status, "Completed")) doneM++;
        for (int i = 0; i < volProfileCount; i++) if (volSameText(volProfiles[i].approvalStatus, "Pending Approval")) pendingApps++;

        printf(" Live Force: Roster: %d | Pending Apps: %d | Missions Completed: %d/%d\n",
               volProfileCount, pendingApps, doneM, volMissionCount);
        printDivider(70);

        printf(" [1] Review & Approve Volunteer Applications\n");
        printf(" [2] Assign New Mission (Flood / Dengue / Fire / Cyclone)\n");
        printf(" [3] Monitor All Active Mission Statuses\n");
        printf(" [4] Review Relief Logs & Dispatch Backup Requests\n");
        printf(" [5] Monitor Water Clearance, Platelet SOS & Field Surveys\n");
        printf(" [0] Back to Central Dashboard\n");
        printDivider(70);
        printf(" Enter choice: ");

        choice = volReadInt();
        if (choice == 1) volAdminReviewProfiles();
        else if (choice == 2) volAdminAssignMission();
        else if (choice == 3) {
            clearScreen();
            printHeaderBox("ALL VOLUNTEER MISSIONS", "Active Field Assignments");
            for (int i = 0; i < volMissionCount; i++) {
                printf(" ID:%d | [%-8s | %-8s] %-22s | Vol: %-12s | Status: %s\n",
                       volMissions[i].taskID, volMissions[i].disasterType, volMissions[i].priority,
                       volMissions[i].location, volMissions[i].assignedTo, volMissions[i].status);
            }
            pauseScreen();
        }
        else if (choice == 4) volAdminReportsAndBackups();
        else if (choice == 5) volAdminFieldAnalytics();
    } while (choice != 0);
}

/* ---------------- 7. VOLUNTEER FIELD PORTAL (Role 3) ---------------- */

void volManageProfile(struct User *currentUser) {
    clearScreen();
    printHeaderBox("MY VOLUNTEER PROFILE & AVAILABILITY", "Update Duty Status & Skills");

    int idx = -1;
    for (int i = 0; i < volProfileCount; i++) {
        if (volSameText(volProfiles[i].username, currentUser->username)) {
            idx = i;
            break;
        }
    }

    if (idx != -1) {
        printf(" Volunteer ID       : %d\n", volProfiles[idx].volunteerID);
        printf(" Username           : %s\n", volProfiles[idx].username);
        printf(" Full Name          : %s\n", volProfiles[idx].name);
        printf(" Phone Number       : %s\n", volProfiles[idx].phone);
        printf(" Assigned Zone      : %s\n", volProfiles[idx].assignedZone);
        printf(" Response Specialty : %s\n", volProfiles[idx].specialty);
        printf(" Skills             : %s\n", volProfiles[idx].skills);
        printf(" Missions Completed : %d\n", volProfiles[idx].missionsCompleted);
        printf(" Availability       : %s\n", volProfiles[idx].availability);
        printf(" Account Status     : %s\n", volProfiles[idx].approvalStatus);
        printDivider(70);
        printf(" [1] Update Availability (Available / On Mission / Off Duty)\n");
        printf(" [2] Update Field Zone, Specialty & Skills\n");
        printf(" [0] Back\n");
        printf(" Enter choice: ");

        int ch = volReadInt();
        if (ch == 1) {
            printf(" New Availability: ");
            volReadText(volProfiles[idx].availability, 20);
            volSaveAllFiles();
            printf("\n [Success] Availability updated!\n");
        } else if (ch == 2) {
            printf(" New Field Zone: "); volReadText(volProfiles[idx].assignedZone, 40);
            printf(" Primary Specialty: "); volReadText(volProfiles[idx].specialty, 30);
            printf(" Updated Skills: "); volReadText(volProfiles[idx].skills, 100);
            volSaveAllFiles();
            printf("\n [Success] Profile updated!\n");
        }
    } else {
        /* Auto-create profile if volunteer user isn't in list yet */
        volProfiles[volProfileCount].volunteerID = 1001 + volProfileCount;
        strcpy(volProfiles[volProfileCount].username, currentUser->username);
        strcpy(volProfiles[volProfileCount].name, currentUser->fullName);
        strcpy(volProfiles[volProfileCount].phone, currentUser->phone);
        strcpy(volProfiles[volProfileCount].assignedZone, currentUser->address);
        strcpy(volProfiles[volProfileCount].specialty, "All-Disaster");
        strcpy(volProfiles[volProfileCount].skills, "Field Rescue, First Aid, Rapid Survey");
        strcpy(volProfiles[volProfileCount].availability, "Available");
        strcpy(volProfiles[volProfileCount].approvalStatus, "Approved");
        volProfiles[volProfileCount].missionsCompleted = 0;
        volProfileCount++;
        volSaveAllFiles();
        printf(" [Success] Field profile activated for %s!\n", currentUser->username);
    }
    pauseScreen();
}

void volViewMissions(struct User *currentUser) {
    clearScreen();
    printHeaderBox("ASSIGNED FIELD MISSIONS", "View Personal or All Squad Missions");
    printf(" [1] My Missions (%s)   [2] All Squad Missions: ", currentUser->username);
    int filter = volReadInt();

    printf("\n %-5s | %-9s | %-8s | %-20s | %-12s | %-11s | %-22s\n", "ID", "Disaster", "Priority", "Location", "Assigned To", "Status", "Task");
    printDivider(94);

    int count = 0;
    for (int i = 0; i < volMissionCount; i++) {
        if (filter == 2 || volSameText(volMissions[i].assignedTo, currentUser->username)) {
            printf(" %-5d | %-9s | %-8s | %-20s | %-12s | %-11s | %-22s\n",
                   volMissions[i].taskID, volMissions[i].disasterType, volMissions[i].priority,
                   volMissions[i].location, volMissions[i].assignedTo, volMissions[i].status, volMissions[i].description);
            count++;
        }
    }
    if (count == 0) printf(" No missions found.\n");
    pauseScreen();
}

void volUpdateMissionStatus(struct User *currentUser) {
    clearScreen();
    printHeaderBox("UPDATE MISSION TASK STATUS", "Advance Field Mission Progress");

    for (int i = 0; i < volMissionCount; i++) {
        printf(" ID:%d | [%-8s | %-8s] %-20s | Vol: %-12s | Status: %s\n",
               volMissions[i].taskID, volMissions[i].disasterType, volMissions[i].priority,
               volMissions[i].location, volMissions[i].assignedTo, volMissions[i].status);
    }

    printf("\n Enter Mission Task ID (0 to back): ");
    int id = volReadInt();
    for (int i = 0; i < volMissionCount; i++) {
        if (volMissions[i].taskID == id) {
            printf(" [1] Pending  [2] Assigned  [3] In Progress  [4] Completed  [5] Cancelled\n");
            printf(" Enter choice (1-5): ");
            int st = volReadInt();
            if (st == 1) strcpy(volMissions[i].status, "Pending");
            else if (st == 2) strcpy(volMissions[i].status, "Assigned");
            else if (st == 3) strcpy(volMissions[i].status, "In Progress");
            else if (st == 4) {
                strcpy(volMissions[i].status, "Completed");
                for (int v = 0; v < volProfileCount; v++) {
                    if (volSameText(volProfiles[v].username, currentUser->username)) {
                        volProfiles[v].missionsCompleted++;
                        break;
                    }
                }
            } else if (st == 5) strcpy(volMissions[i].status, "Cancelled");
            else return;

            volSaveAllFiles();
            logAuditEvent(currentUser->username, "Updated Mission Status");
            printf("\n [Success] Task #%d updated to '%s'!\n", id, volMissions[i].status);
            pauseScreen();
            return;
        }
    }
}

void volManageMissingPersons(void) {
    clearScreen();
    printHeaderBox("MISSING & TRAPPED PERSONS REGISTRY", "Search & Rescue Tracker");
    printf(" %-5s | %-9s | %-20s | %-4s | %-26s | %-12s\n", "ID", "Disaster", "Person Name", "Age", "Last Seen Location", "Status");
    printDivider(86);

    for (int i = 0; i < volMissingCount; i++) {
        printf(" %-5d | %-9s | %-20s | %-4d | %-26s | %-12s\n",
               volMissingList[i].reportID, volMissingList[i].disasterType, volMissingList[i].personName,
               volMissingList[i].age, volMissingList[i].lastSeenLocation, volMissingList[i].status);
    }
    printDivider(86);
    printf(" [1] Update Status   [2] Submit New Sighting   [0] Back: ");

    int ch = volReadInt();
    if (ch == 1) {
        printf(" Enter Report ID: ");
        int id = volReadInt();
        for (int i = 0; i < volMissingCount; i++) {
            if (volMissingList[i].reportID == id) {
                printf(" New Status (Missing / Trapped / Rescued / Safe): ");
                volReadText(volMissingList[i].status, 30);
                printf("\n [Success] Record updated!\n");
                pauseScreen();
                return;
            }
        }
    } else if (ch == 2) {
        volMissingList[volMissingCount].reportID = 301 + volMissingCount;
        volChooseDisaster(volMissingList[volMissingCount].disasterType, 30);
        printf(" Person Name: "); volReadText(volMissingList[volMissingCount].personName, 50);
        printf(" Age: "); volMissingList[volMissingCount].age = volReadInt();
        printf(" Last Seen Location: "); volReadText(volMissingList[volMissingCount].lastSeenLocation, 80);
        strcpy(volMissingList[volMissingCount].status, "Missing");
        volMissingCount++;
        printf("\n [Success] Sighting added!\n");
        pauseScreen();
    }
}

void volMarkAreaReport(void) {
    char disaster[30], location[80], notes[120], logLine[300];
    clearScreen();
    printHeaderBox("MARK AREA & SUBMIT FIELD REPORT", "Hazard Zone Situation Log");

    volChooseDisaster(disaster, 30);
    printf(" Area / Location Address: "); volReadText(location, 80);
    printf(" Field Report / Hazard Notes: "); volReadText(notes, 120);

    sprintf(logLine, "[%s] Location: %s | Report: %s", disaster, location, notes);
    volAppendLog("sdrm_vol_reports.txt", logLine);

    printf("\n [Success] Field report saved to sdrm_vol_reports.txt!\n");
    pauseScreen();
}

void volLogRelief(struct User *currentUser) {
    char logLine[300];
    clearScreen();
    printHeaderBox("LOG RELIEF DISTRIBUTION RECORD", "Track Food, Water & Medical Kits");

    volReliefLogs[volReliefCount].logID = 501 + volReliefCount;
    strcpy(volReliefLogs[volReliefCount].volunteerUser, currentUser->username);
    volChooseDisaster(volReliefLogs[volReliefCount].disasterType, 30);

    printf(" Distribution Area / Shelter: "); volReadText(volReliefLogs[volReliefCount].area, 80);
    printf(" Items Distributed: "); volReadText(volReliefLogs[volReliefCount].itemsDistributed, 120);
    printf(" Families Served: ");
    int f = volReadInt();
    volReliefLogs[volReliefCount].familiesServed = (f > 0) ? f : 1;

    sprintf(logLine, "Log#%d | [%s] Volunteer: %s | Area: %s | Items: %s | Families: %d",
            volReliefLogs[volReliefCount].logID, volReliefLogs[volReliefCount].disasterType,
            currentUser->username, volReliefLogs[volReliefCount].area,
            volReliefLogs[volReliefCount].itemsDistributed, volReliefLogs[volReliefCount].familiesServed);
    volAppendLog("sdrm_vol_relief.txt", logLine);

    volReliefCount++;
    printf("\n [Success] Relief log saved!\n");
    pauseScreen();
}

void volRequestBackup(struct User *currentUser) {
    char logLine[300];
    clearScreen();
    printHeaderBox("REQUEST EMERGENCY BACKUP", "Escalate Boat, Ambulance or Fire Support");

    volBackups[volBackupCount].reqID = 701 + volBackupCount;
    strcpy(volBackups[volBackupCount].volunteerUser, currentUser->username);
    volChooseDisaster(volBackups[volBackupCount].disasterType, 30);

    printf(" Current Operation Location: "); volReadText(volBackups[volBackupCount].location, 80);
    printf(" Urgency Level (High / Critical): "); volReadText(volBackups[volBackupCount].urgency, 20);
    printf(" Support Needed: "); volReadText(volBackups[volBackupCount].reason, 120);
    strcpy(volBackups[volBackupCount].dispatchStatus, "Open");

    sprintf(logLine, "[EMERGENCY-BACKUP] Location: %s | Reason: %s",
            volBackups[volBackupCount].location, volBackups[volBackupCount].reason);
    volAppendLog("sdrm_vol_reports.txt", logLine);

    volBackupCount++;
    logAuditEvent(currentUser->username, "Requested Emergency Backup");
    printf("\n [Success] Backup Request #%d sent to Admin!\n", volBackups[volBackupCount - 1].reqID);
    pauseScreen();
}

void volTrainingProgram(struct User *currentUser) {
    int choice;
    char logLine[200];
    do {
        clearScreen();
        printHeaderBox("VOLUNTEER TRAINING & CERTIFICATION", "Rescue & Medical Readiness Courses");
        printf(" %-5s | %-46s | %-10s | %-8s | %-11s\n", "ID", "Course Title", "Category", "Duration", "Status");
        printDivider(88);

        for (int i = 0; i < volTrainingCount; i++) {
            printf(" %-5d | %-46s | %-10s | %-8s | %-11s\n",
                   volTrainings[i].courseID, volTrainings[i].title,
                   volTrainings[i].category, volTrainings[i].duration, volTrainings[i].status);
        }
        printDivider(88);
        printf(" [1] Enroll in Course   [2] Mark Completed   [0] Back: ");
        choice = volReadInt();

        if (choice == 1 || choice == 2) {
            printf(" Enter Course ID: ");
            int cid = volReadInt();
            for (int i = 0; i < volTrainingCount; i++) {
                if (volTrainings[i].courseID == cid) {
                    if (choice == 1) strcpy(volTrainings[i].status, "Enrolled");
                    else strcpy(volTrainings[i].status, "Completed");

                    sprintf(logLine, "User: %s | Course#%d: %s | Status: %s",
                            currentUser->username, cid, volTrainings[i].title, volTrainings[i].status);
                    volAppendLog("sdrm_vol_training.txt", logLine);
                    printf("\n [Success] Course status updated to %s!\n", volTrainings[i].status);
                    pauseScreen();
                    break;
                }
            }
        }
    } while (choice != 0);
}

void volViewEmergencyContacts(void) {
    clearScreen();
    printHeaderBox("EMERGENCY CONTACTS & WATER SOURCES", "Quick Tactical Reference");
    printf(" National Emergency Helpline      : 999\n");
    printf(" Fire Service & Civil Defence     : 16163\n");
    printf(" DGHS Health & Outbreak Helpline  : 16263\n");
    printf(" Disaster Management Control Room : 1090\n");
    printf(" SDRM 24/7 Control Room Hotline   : +253-35-077\n");
    printDivider(70);
    printf(" NEARBY FIRE HYDRANTS & CLEAN WATER SOURCES:\n");
    printf("  - Dhanmondi Lake Pump Station (Zone A)\n");
    printf("  - Hatirjheel South Hydrant Point (Zone B)\n");
    printf("  - Mirpur-10 WASA Overhead Reservoir (Zone C)\n");
    pauseScreen();
}

void volVerifyDirtyWater(struct User *currentUser) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("DIRTY-WATER FIELD VERIFICATION", "Reported -> Sprayed -> Cleared");
        printf(" %-5s | %-11s | %-10s | %-24s | %-9s | %-12s\n", "ID", "Context", "Zone", "Exact Location", "Status", "Verified By");
        printDivider(84);

        for (int i = 0; i < volWaterCount; i++) {
            printf(" %-5d | %-11s | %-10s | %-24s | %-9s | %-12s\n",
                   volWaterReports[i].reportID, volWaterReports[i].disasterContext, volWaterReports[i].wardOrZone,
                   volWaterReports[i].location, volWaterReports[i].status, volWaterReports[i].verifiedBy);
        }
        printDivider(84);
        printf(" [1] Verify & Update Status (Reported -> Sprayed -> Cleared)\n");
        printf(" [2] Show Pending ('Reported') Sites Only\n");
        printf(" [0] Back\n Enter choice: ");

        choice = volReadInt();
        if (choice == 2) {
            clearScreen();
            printHeaderBox("PENDING ('REPORTED') WATER SITES", "Priority Inspection List");
            for (int i = 0; i < volWaterCount; i++) {
                if (volSameText(volWaterReports[i].status, "Reported")) {
                    printf(" ID:%d | [%s | %s] %s - %s (By: %s)\n",
                           volWaterReports[i].reportID, volWaterReports[i].disasterContext, volWaterReports[i].wardOrZone,
                           volWaterReports[i].location, volWaterReports[i].description, volWaterReports[i].reportedBy);
                }
            }
            pauseScreen();
        } else if (choice == 1) {
            printf(" Enter Report ID: ");
            int id = volReadInt();
            for (int i = 0; i < volWaterCount; i++) {
                if (volWaterReports[i].reportID == id) {
                    printf(" [1] Reported   [2] Sprayed   [3] Cleared : ");
                    int st = volReadInt();
                    if (st == 1) strcpy(volWaterReports[i].status, "Reported");
                    else if (st == 2) strcpy(volWaterReports[i].status, "Sprayed");
                    else if (st == 3) strcpy(volWaterReports[i].status, "Cleared");
                    else break;

                    strcpy(volWaterReports[i].verifiedBy, currentUser->username);
                    volSaveAllFiles();
                    logAuditEvent(currentUser->username, "Verified Water Report");
                    printf("\n [Success] Report #%d updated to %s!\n", id, volWaterReports[i].status);
                    pauseScreen();
                    break;
                }
            }
        }
    } while (choice != 0);
}

void volCoordinatePlatelet(void) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("PLATELET & BLOOD SOS COORDINATION", "Match Donors to Emergency Requests");
        printf(" %-5s | %-12s | %-15s | %-5s | %-5s | %-22s | %-13s | %-12s\n", "SOS#", "Disaster", "Patient", "Group", "Units", "Hospital", "Donor", "Status");
        printDivider(96);

        for (int i = 0; i < volPlateletCount; i++) {
            printf(" %-5d | %-12s | %-15s | %-5s | %-5d | %-22s | %-13s | %-12s\n",
                   volPlateletSOS[i].sosID, volPlateletSOS[i].disasterType, volPlateletSOS[i].patientName,
                   volPlateletSOS[i].bloodGroup, volPlateletSOS[i].unitsNeeded, volPlateletSOS[i].hospital,
                   volPlateletSOS[i].assignedDonor, volPlateletSOS[i].status);
        }

        printf("\n --- DONOR DIRECTORY ---\n");
        for (int i = 0; i < volDonorCount; i++) {
            printf(" Donor#%d | %-16s | %-4s | %-13s | %-13s | %s\n",
                   volDonors[i].donorID, volDonors[i].name, volDonors[i].bloodGroup,
                   volDonors[i].area, volDonors[i].phone, volDonors[i].available ? "[Available]" : "[Cooldown]");
        }
        printDivider(96);
        printf(" [1] Match Donor to SOS   [2] Mark Fulfilled   [3] Add New Donor   [0] Back: ");
        choice = volReadInt();

        if (choice == 1) {
            printf(" Enter SOS#: ");
            int sosId = volReadInt();
            int sIdx = -1;
            for (int i = 0; i < volPlateletCount; i++) {
                if (volPlateletSOS[i].sosID == sosId) { sIdx = i; break; }
            }
            if (sIdx == -1) continue;

            printf("\n Available Donors for %s:\n", volPlateletSOS[sIdx].bloodGroup);
            for (int d = 0; d < volDonorCount; d++) {
                if (volDonors[d].available && (volSameText(volDonors[d].bloodGroup, volPlateletSOS[sIdx].bloodGroup) || volSameText(volDonors[d].bloodGroup, "O-"))) {
                    printf("  -> Donor#%d: %s (%s) | Area: %s | Phone: %s\n",
                           volDonors[d].donorID, volDonors[d].name, volDonors[d].bloodGroup, volDonors[d].area, volDonors[d].phone);
                }
            }
            printf(" Enter Donor# to assign (0 to cancel): ");
            int did = volReadInt();
            for (int d = 0; d < volDonorCount; d++) {
                if (volDonors[d].donorID == did) {
                    strcpy(volPlateletSOS[sIdx].assignedDonor, volDonors[d].name);
                    strcpy(volPlateletSOS[sIdx].donorPhone, volDonors[d].phone);
                    strcpy(volPlateletSOS[sIdx].status, "Donor Assigned");
                    volDonors[d].available = 0;
                    volSaveAllFiles();
                    logAuditEvent("Volunteer", "Assigned Platelet Donor");
                    printf("\n [Success] Donor '%s' linked to SOS#%d!\n", volDonors[d].name, sosId);
                    pauseScreen();
                    break;
                }
            }
        } else if (choice == 2) {
            printf(" Enter SOS# to mark Fulfilled: ");
            int sosId = volReadInt();
            for (int i = 0; i < volPlateletCount; i++) {
                if (volPlateletSOS[i].sosID == sosId) {
                    strcpy(volPlateletSOS[i].status, "Fulfilled");
                    volSaveAllFiles();
                    printf("\n [Success] SOS#%d marked as Fulfilled!\n", sosId);
                    pauseScreen();
                    break;
                }
            }
        } else if (choice == 3) {
            volDonors[volDonorCount].donorID = volDonorCount + 1;
            printf(" Donor Name: "); volReadText(volDonors[volDonorCount].name, 50);
            printf(" Blood Group: "); volReadText(volDonors[volDonorCount].bloodGroup, 10);
            printf(" Area: "); volReadText(volDonors[volDonorCount].area, 50);
            printf(" Phone: "); volReadText(volDonors[volDonorCount].phone, 20);
            volDonors[volDonorCount].available = 1;
            volDonorCount++;
            printf("\n [Success] Donor added!\n");
            pauseScreen();
        }
    } while (choice != 0);
}

void volLogFieldSurvey(struct User *currentUser) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("DOOR-TO-DOOR FIELD SURVEY LOGGER", "Cases, Breeding Spots & Hazards");
        printf(" %-5s | %-8s | %-14s | %-11s | %-8s | %-28s | %-16s\n", "Log#", "Disaster", "Survey Type", "Ward/Zone", "Risk", "Details", "Action");
        printDivider(96);

        for (int i = 0; i < volSurveyCount; i++) {
            printf(" %-5d | %-8s | %-14s | %-11s | %-8s | %-28s | %-16s\n",
                   volSurveys[i].entryID, volSurveys[i].disasterType, volSurveys[i].logType,
                   volSurveys[i].wardOrZone, volSurveys[i].severity, volSurveys[i].details, volSurveys[i].actionTaken);
        }
        printDivider(96);
        printf(" [1] Log Patient Case   [2] Log Breeding Spot   [3] Log Field Hazard   [0] Back: ");
        choice = volReadInt();

        if (choice >= 1 && choice <= 3) {
            volSurveys[volSurveyCount].entryID = 601 + volSurveyCount;
            strcpy(volSurveys[volSurveyCount].volunteerUser, currentUser->username);
            volChooseDisaster(volSurveys[volSurveyCount].disasterType, 25);

            printf(" Ward / Zone: "); volReadText(volSurveys[volSurveyCount].wardOrZone, 40);
            printf(" Exact Location: "); volReadText(volSurveys[volSurveyCount].location, 80);

            if (choice == 1) strcpy(volSurveys[volSurveyCount].logType, "Patient Case");
            else if (choice == 2) strcpy(volSurveys[volSurveyCount].logType, "Breeding Spot");
            else strcpy(volSurveys[volSurveyCount].logType, "Field Hazard");

            printf(" Details: "); volReadText(volSurveys[volSurveyCount].details, 120);
            printf(" Action Taken: "); volReadText(volSurveys[volSurveyCount].actionTaken, 60);
            printf(" Risk / Severity (Low / Moderate / High / Critical): "); volReadText(volSurveys[volSurveyCount].severity, 20);

            volSurveyCount++;
            volSaveAllFiles();
            logAuditEvent(currentUser->username, "Logged Field Survey");
            printf("\n [Success] Survey Entry #%d saved!\n", volSurveys[volSurveyCount - 1].entryID);
            pauseScreen();
        }
    } while (choice != 0);
}

void volOperationsPortal(struct User *currentUser) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("VOLUNTEER FIELD OPERATIONS DASHBOARD", "All-Hazard Rescue, Water, Platelet SOS & Surveys");

        int doneM = 0;
        for (int i = 0; i < volMissionCount; i++) if (volSameText(volMissions[i].status, "Completed")) doneM++;

        printf(" Operator: %s (%s) | Missions Completed: %d/%d\n", currentUser->fullName, currentUser->username, doneM, volMissionCount);
        printDivider(70);

        printf(" [1]  View / Update My Volunteer Profile & Availability\n");
        printf(" [2]  View Field Missions (My Missions / All Squad)\n");
        printf(" [3]  Update Mission Task Status\n");
        printf(" [4]  Missing & Trapped Persons Registry\n");
        printf(" [5]  Mark Area & Submit Field Report\n");
        printf(" [6]  Log Relief Distribution Record\n");
        printf(" [7]  Request Emergency Backup\n");
        printf(" [8]  Volunteer Training & Certification Program\n");
        printf(" [9]  Emergency Contacts & Field Water Sources\n");
        printDivider(70);
        printf(" [10] Verify & Clear Dirty-Water Reports (Reported -> Cleared)\n");
        printf(" [11] Emergency Platelet & Blood SOS Coordination\n");
        printf(" [12] Field Case, Breeding-Spot & Hazard Survey Logger\n");
        printf(" [0]  Back to Central Dashboard\n");
        printDivider(70);
        printf(" Enter choice: ");

        choice = volReadInt();
        if (choice == 1) volManageProfile(currentUser);
        else if (choice == 2) volViewMissions(currentUser);
        else if (choice == 3) volUpdateMissionStatus(currentUser);
        else if (choice == 4) volManageMissingPersons();
        else if (choice == 5) volMarkAreaReport();
        else if (choice == 6) volLogRelief(currentUser);
        else if (choice == 7) volRequestBackup(currentUser);
        else if (choice == 8) volTrainingProgram(currentUser);
        else if (choice == 9) volViewEmergencyContacts();
        else if (choice == 10) volVerifyDirtyWater(currentUser);
        else if (choice == 11) volCoordinatePlatelet();
        else if (choice == 12) volLogFieldSurvey(currentUser);
    } while (choice != 0);
}

/* ---------------- 8. MAIN ROLE ROUTER (PUBLIC ENTRY) ---------------- */

void volunteerMenu(struct User *currentUser) {
    if (currentUser == NULL) return;
    volLoadAllFiles();
    setThemeByCategory("Tactical / Joint Force Ops");

    if (currentUser->role == 1) {
        volAdminPortal();
    } else if (currentUser->role == 2) {
        volCitizenPortal(currentUser);
    } else if (currentUser->role == 3) {
        volOperationsPortal(currentUser);
    } else {
        printf("\n [Error] Unauthorized role (%d).\n", currentUser->role);
        pauseScreen();
    }

    setUITheme(THEME_MAIN);
}

void volSeedAllData(void) {
    volLoadAllFiles();
}

double trnGetTotalOfflineRevenue(void) {
    volLoadAllFiles();
    double rev = 0.0;
    for (int i = 0; i < volTrainingCount; i++) {
        if (volSameText(volTrainings[i].status, "Enrolled") ||
            volSameText(volTrainings[i].status, "Completed")) {
            rev += 1500.0;
        }
    }
    return rev;
}

#endif /* VOLUNTEER_H */
