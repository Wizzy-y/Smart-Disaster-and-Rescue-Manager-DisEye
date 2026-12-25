#ifndef TRAINING_V4_H
#define TRAINING_V4_H

/* =========================================================================
   SDRM v4.5 — HYBRID TRAINING ACADEMY (ONLINE FREE + OFFLINE PAID TICKET)
   Mounted Inside: Volunteer Section (volunteer.h)
   Data Files: sdrm_trainings.txt, sdrm_training_regs.txt, training_passes.txt
   Public Entry Points:
     - trnSeedAllData(void);
     - trnGetTotalOfflineRevenue(void);
     - trainingAcademyMenu(const char *username, const char *fullName, const char *phone, int role);
   ========================================================================= */

#include "common.h"
#include <ctype.h>

#define TRN_MAX_COURSES 60
#define TRN_MAX_REGS    300

struct TrainingProgram {
    int id;
    char title[60];
    char category[25];       /* Flood, Dengue, Fire, First Aid, All-Hazard */
    int isOffline;           /* 0 = Online (FREE), 1 = Offline (PAID Ticket) */
    double regFee;           /* 0.0 for Online, >0 for Offline */
    char schedule[30];       /* e.g. 2026-12-19 07:30 PM */
    char duration[20];       /* e.g. 2 Hours / 2 Days */
    char locationOrLink[65]; /* Meeting Link (Online) or Venue (Offline) */
    int maxSeats;
    int enrolledCount;
    char status[16];         /* Active, Paused, Closed */
    char description[110];
};

struct TrainingRegistration {
    char passId[28];         /* TRN-ONL-XXXX or TRN-OFF-XXXX */
    int courseId;
    char courseTitle[60];
    int isOffline;
    char username[30];
    char fullName[50];
    char phone[25];
    char payMethod[20];      /* FREE / bKash / Nagad / Rocket / Visa/Card */
    double feePaid;
    char completionStatus[20]; /* Enrolled / Completed */
    char regDate[20];
};

/* ---------------- ISOLATED SAFE HELPERS ---------------- */
static inline void trnClearBuf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static inline int trnReadInt(void) {
    int val;
    if (scanf("%d", &val) != 1) {
        trnClearBuf();
        return -1;
    }
    trnClearBuf();
    return val;
}

static inline double trnReadDouble(void) {
    double val;
    if (scanf("%lf", &val) != 1) {
        trnClearBuf();
        return -1.0;
    }
    trnClearBuf();
    return val;
}

static inline void trnReadLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) trnClearBuf();
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

static inline void trnSanitize(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|' || str[i] == ',') str[i] = ' ';
    }
}

static inline int trnStrCaseCmp(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static inline void trnCurrentDate(char *buf, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) strftime(buf, size, "%Y-%m-%d", t);
    else snprintf(buf, size, "2026-12-06");
}

static inline void trnInitRand(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL) ^ 0x3B91);
        seeded = 1;
    }
}

static void trnAuditLog(const char *actor, const char *action, const char *detail) {
    char aBuf[40], msg[160];
    snprintf(aBuf, sizeof(aBuf), "%s", (actor && actor[0]) ? actor : "Volunteer");
    snprintf(msg, sizeof(msg), "[TRAINING] %s - %s", action, detail);
    trnSanitize(aBuf);
    trnSanitize(msg);
    logAuditEvent(aBuf, msg);
}

/* ---------------- FILE PERSISTENCE ---------------- */
static void trnSaveCourses(const struct TrainingProgram list[], int count) {
    FILE *fp = fopen("sdrm_trainings.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%d|%.2f|%s|%s|%s|%d|%d|%s|%s\n",
                list[i].id, list[i].title, list[i].category,
                list[i].isOffline, list[i].regFee, list[i].schedule,
                list[i].duration, list[i].locationOrLink,
                list[i].maxSeats, list[i].enrolledCount,
                list[i].status, list[i].description);
    }
    fclose(fp);
}

static void trnSaveRegs(const struct TrainingRegistration list[], int count) {
    FILE *fp = fopen("sdrm_training_regs.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%s|%d|%s|%s|%s|%s|%.2f|%s|%s\n",
                list[i].passId, list[i].courseId, list[i].courseTitle,
                list[i].isOffline, list[i].username, list[i].fullName,
                list[i].phone, list[i].payMethod, list[i].feePaid,
                list[i].completionStatus, list[i].regDate);
    }
    fclose(fp);
}

static void trnSeedAllData(void) {
    FILE *check = fopen("sdrm_trainings.txt", "r");
    if (check != NULL) {
        fclose(check);
    } else {
        struct TrainingProgram seed[4] = {
            {401, "Emergency CPR & First-Aid Basics (Webinar)", "First Aid", 0, 0.00,
             "2026-12-15 08:00 PM", "2 Hours", "Google Meet (meet.sdrm.bd/cpr-live)",
             200, 68, "Active", "Live interactive online session on CPR, bleeding control & shock triage."},
            {402, "Aedes Control & Dengue Triage Masterclass", "Dengue", 0, 0.00,
             "2026-12-19 07:30 PM", "90 Mins", "Zoom Live (zoom.sdrm.bd/dengue-101)",
             150, 49, "Active", "Online workshop on platelet danger signs, fogging safety & donor matching."},
            {403, "Hands-On Swift-Water Flood Rescue Bootcamp", "Flood", 1, 500.00,
             "2026-12-23 09:00 AM", "2 Days", "Hatirjheel Water Training Jetty Dhaka",
             40, 18, "Active", "Practical rescue boat handling, life-jacket drill & field kit included."},
            {404, "Fire Extinguisher & Burn Evacuation Drill", "Fire", 1, 350.00,
             "2026-12-28 10:00 AM", "1 Day", "DIU Smart City Open Field Ashulia",
             60, 24, "Active", "Live extinguisher operation, smoke evacuation & printed certificate."}
        };
        trnSaveCourses(seed, 4);
    }

    FILE *rCheck = fopen("sdrm_training_regs.txt", "r");
    if (rCheck != NULL) {
        fclose(rCheck);
    } else {
        FILE *rfp = fopen("sdrm_training_regs.txt", "w");
        if (rfp) {
            fprintf(rfp, "TRN-ONL-2104|401|Emergency CPR & First-Aid Basics (Webinar)|0|volunteer_01|Tanvir Ahmed|01711-223344|FREE|0.00|Completed|2026-12-02\n");
            fprintf(rfp, "TRN-OFF-7412|403|Hands-On Swift-Water Flood Rescue Bootcamp|1|sadia_vol|Sadia Islam|01819-556677|bKash|500.00|Enrolled|2026-12-04\n");
            fprintf(rfp, "TRN-OFF-7489|404|Fire Extinguisher & Burn Evacuation Drill|1|volunteer_01|Tanvir Ahmed|01711-223344|Nagad|350.00|Enrolled|2026-12-05\n");
            fclose(rfp);
        }
    }
}

static int trnLoadCourses(struct TrainingProgram list[], int maxCount) {
    trnSeedAllData();
    FILE *fp = fopen("sdrm_trainings.txt", "r");
    if (!fp) return 0;

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%d|%59[^|]|%24[^|]|%d|%lf|%29[^|]|%19[^|]|%64[^|]|%d|%d|%15[^|]|%109[^\n]\n",
                  &list[count].id, list[count].title, list[count].category,
                  &list[count].isOffline, &list[count].regFee, list[count].schedule,
                  list[count].duration, list[count].locationOrLink,
                  &list[count].maxSeats, &list[count].enrolledCount,
                  list[count].status, list[count].description) == 12) {
        count++;
    }
    fclose(fp);
    return count;
}

static int trnLoadRegs(struct TrainingRegistration list[], int maxCount) {
    trnSeedAllData();
    FILE *fp = fopen("sdrm_training_regs.txt", "r");
    if (!fp) return 0;

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%27[^|]|%d|%59[^|]|%d|%29[^|]|%49[^|]|%24[^|]|%19[^|]|%lf|%19[^|]|%19[^\n]\n",
                  list[count].passId, &list[count].courseId, list[count].courseTitle,
                  &list[count].isOffline, list[count].username, list[count].fullName,
                  list[count].phone, list[count].payMethod, &list[count].feePaid,
                  list[count].completionStatus, list[count].regDate) == 11) {
        count++;
    }
    fclose(fp);
    return count;
}

static double trnGetTotalOfflineRevenue(void) {
    struct TrainingRegistration regs[TRN_MAX_REGS];
    int count = trnLoadRegs(regs, TRN_MAX_REGS);
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += regs[i].feePaid;
    }
    return total;
}

static void trnPrintPassReceipt(const struct TrainingRegistration *r, const struct TrainingProgram *c) {
    clearScreen();
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("%s             SDRM TRAINING ACADEMY — %s PASS                 %s\n",
           CLR_BOLD CLR_BRIGHT_WHITE, c->isOffline ? "OFFLINE TICKET" : "ONLINE ACCESS ", CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  Pass / Ticket ID : %s%s%s\n", CLR_TH_ACCENT, r->passId, CLR_RESET);
    printf("  Status           : %s[ ENROLLED ]%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printDivider(70);
    printf("  Course           : %s%s%s\n", CLR_BRIGHT_WHITE, c->title, CLR_RESET);
    printf("  Category / Mode  : %s  |  %s\n", c->category, c->isOffline ? "OFFLINE (In-Person)" : "ONLINE (Virtual)");
    printf("  Schedule         : %s (%s)\n", c->schedule, c->duration);
    printf("  %-16s : %s%s%s\n", c->isOffline ? "Training Venue" : "Meeting Link",
           CLR_TH_PRIMARY, c->locationOrLink, CLR_RESET);
    printDivider(70);
    printf("  Trainee          : %s%s%s (%s)\n", CLR_BRIGHT_WHITE, r->fullName, CLR_RESET, r->phone);
    if (c->isOffline) {
        printf("  Payment Method   : %s%s%s  |  Reg Fee Paid: %sBDT %.2f%s\n",
               CLR_TH_PRIMARY, r->payMethod, CLR_RESET, CLR_BRIGHT_GREEN, r->feePaid, CLR_RESET);
    } else {
        printf("  Registration Fee : %sFREE (Online Course — No Payment Needed)%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    }
    printDivider(70);
    printf("  %sPass saved to 'training_passes.txt'. Bring Pass ID for certification!%s\n", CLR_DIM, CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
}

/* ---------------- BROWSE COURSES ---------------- */
static void trnBrowseCourses(int showAllForAdmin) {
    clearScreen();
    struct TrainingProgram list[TRN_MAX_COURSES];
    int count = trnLoadCourses(list, TRN_MAX_COURSES);

    printHeaderBox(
        showAllForAdmin ? "ALL TRAINING PROGRAMS (ADMIN CATALOG)" : "AVAILABLE TRAINING & CERTIFICATION PROGRAMS",
        "Online Courses = FREE  |  Offline Practical Bootcamps = Paid Ticket"
    );

    int shown = 0;
    for (int i = 0; i < count; i++) {
        if (!showAllForAdmin && trnStrCaseCmp(list[i].status, "Active") != 0) continue;
        shown++;

        int pct = (list[i].maxSeats > 0) ? (list[i].enrolledCount * 100) / list[i].maxSeats : 0;
        if (pct > 100) pct = 100;

        printf(" %sID:%d%s %s%s%s\n",
               CLR_TH_PRIMARY, list[i].id, CLR_RESET,
               CLR_BRIGHT_WHITE, list[i].title, CLR_RESET);
        printf("    Mode     : ");
        if (list[i].isOffline) {
            printf("%s[OFFLINE - BDT %.0f Ticket]%s", CLR_TH_ACCENT, list[i].regFee, CLR_RESET);
        } else {
            printf("%s[ONLINE - FREE]%s", CLR_BRIGHT_GREEN, CLR_RESET);
        }
        if (showAllForAdmin) {
            const char *stClr = (trnStrCaseCmp(list[i].status, "Active") == 0) ? CLR_BRIGHT_GREEN : CLR_BRIGHT_RED;
            printf("  %s[%s]%s", stClr, list[i].status, CLR_RESET);
        }
        printf("  |  Category: %s\n", list[i].category);
        printf("    Schedule : %-22s | Duration: %s\n", list[i].schedule, list[i].duration);
        printf("    %-8s : %s\n", list[i].isOffline ? "Venue" : "Link", list[i].locationOrLink);
        printf("    Details  : %s%s%s\n", CLR_DIM, list[i].description, CLR_RESET);
        printf("    Seats    : %3d / %-3d Enrolled  ", list[i].enrolledCount, list[i].maxSeats);
        printProgressBar(pct, 16, 0);
        printf("\n");
        printDivider(70);
    }

    if (shown == 0) {
        printf("\n %s[Info]: No active training programs available right now.%s\n", CLR_DIM, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- ENROLL / BOOK SEAT (ONLINE FREE vs OFFLINE PAID) ---------------- */
static void trnEnrollCourse(const char *username, const char *defaultName, const char *defaultPhone) {
    clearScreen();
    trnInitRand();

    struct TrainingProgram list[TRN_MAX_COURSES];
    int count = trnLoadCourses(list, TRN_MAX_COURSES);

    printHeaderBox("ENROLL IN A TRAINING PROGRAM",
                   "Select Course ID to View Full Details & Confirm Seat");

    int activeCount = 0;
    for (int i = 0; i < count; i++) {
        if (trnStrCaseCmp(list[i].status, "Active") != 0) continue;
        activeCount++;
        int left = list[i].maxSeats - list[i].enrolledCount;
        if (left < 0) left = 0;

        printf(" %sID:%d%s  %-42s ", CLR_TH_PRIMARY, list[i].id, CLR_RESET, list[i].title);
        if (list[i].isOffline) printf("%s[OFFLINE %.0f BDT]%s", CLR_TH_ACCENT, list[i].regFee, CLR_RESET);
        else printf("%s[ONLINE FREE]%s    ", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s(%d left)%s\n", CLR_DIM, left, CLR_RESET);
    }

    if (activeCount == 0) {
        printf("\n %s[Info]: No active trainings open for enrollment.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    printDivider(70);
    printf(" %sEnter Course ID to view details & enroll (0 to back):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int cid = trnReadInt();
    if (cid <= 0) return;

    int idx = -1;
    for (int i = 0; i < count; i++) {
        if (list[i].id == cid && trnStrCaseCmp(list[i].status, "Active") == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("\n %s[Error]: Active Course ID #%d not found.%s\n", CLR_BRIGHT_RED, cid, CLR_RESET);
        pauseScreen();
        return;
    }

    struct TrainingProgram *c = &list[idx];
    int seatsLeft = c->maxSeats - c->enrolledCount;

    /* Check duplicate enrollment for logged-in user */
    if (username && username[0]) {
        struct TrainingRegistration existing[TRN_MAX_REGS];
        int rCnt = trnLoadRegs(existing, TRN_MAX_REGS);
        for (int i = 0; i < rCnt; i++) {
            if (existing[i].courseId == c->id && trnStrCaseCmp(existing[i].username, username) == 0) {
                printf("\n %s[Info]: You are already enrolled in '%s'!%s\n", CLR_TH_ACCENT, c->title, CLR_RESET);
                printf("   Your Pass ID: %s%s%s | Status: %s\n",
                       CLR_BRIGHT_GREEN, existing[i].passId, CLR_RESET, existing[i].completionStatus);
                pauseScreen();
                return;
            }
        }
    }

    /* Full Training Details Screen */
    clearScreen();
    printHeaderBox("TRAINING COURSE DETAILS", "Confirm Mode, Schedule & Registration Terms");
    printf("  Course ID    : %s#%d%s\n", CLR_TH_PRIMARY, c->id, CLR_RESET);
    printf("  Course Title : %s%s%s\n", CLR_BRIGHT_WHITE, c->title, CLR_RESET);
    printf("  Category     : %s\n", c->category);
    printf("  Schedule     : %s  (Duration: %s)\n", c->schedule, c->duration);
    printf("  %-12s : %s\n", c->isOffline ? "Venue" : "Online Link", c->locationOrLink);
    printf("  Seats Left   : %s%d%s / %d\n",
           (seatsLeft > 0 ? CLR_BRIGHT_GREEN : CLR_BRIGHT_RED), seatsLeft, CLR_RESET, c->maxSeats);
    if (c->isOffline) {
        printf("  Mode & Fee   : %sOFFLINE PRACTICAL — Registration Ticket: BDT %.2f%s\n",
               CLR_TH_ACCENT, c->regFee, CLR_RESET);
    } else {
        printf("  Mode & Fee   : %sONLINE SESSION — FREE (No Payment Needed)%s\n",
               CLR_BRIGHT_GREEN, CLR_RESET);
    }
    printDivider(70);
    printf("  Syllabus     : %s\n", c->description);
    printDivider(70);

    if (seatsLeft <= 0) {
        printf("\n %s[Full]: Sorry, all seats for this training are booked.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" %sProceed with enrollment? (1 = Yes, 0 = Cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    if (trnReadInt() != 1) return;

    struct TrainingRegistration reg;
    reg.courseId = c->id;
    snprintf(reg.courseTitle, sizeof(reg.courseTitle), "%s", c->title);
    reg.isOffline = c->isOffline;
    snprintf(reg.username, sizeof(reg.username), "%s", (username && username[0]) ? username : "guest");

    if (defaultName && defaultName[0]) {
        printf("\n Trainee Full Name [Enter = %s]: ", defaultName);
    } else {
        printf("\n Trainee Full Name: ");
    }
    trnReadLine(reg.fullName, sizeof(reg.fullName));
    if (reg.fullName[0] == '\0' && defaultName && defaultName[0]) {
        snprintf(reg.fullName, sizeof(reg.fullName), "%s", defaultName);
    }
    trnSanitize(reg.fullName);
    if (reg.fullName[0] == '\0') strcpy(reg.fullName, "SDRM Trainee");

    if (defaultPhone && defaultPhone[0]) {
        printf(" Contact Phone [Enter = %s]: ", defaultPhone);
    } else {
        printf(" Contact Phone (e.g. 017XXXXXXXX): ");
    }
    trnReadLine(reg.phone, sizeof(reg.phone));
    if (reg.phone[0] == '\0' && defaultPhone && defaultPhone[0]) {
        snprintf(reg.phone, sizeof(reg.phone), "%s", defaultPhone);
    }
    trnSanitize(reg.phone);
    if (reg.phone[0] == '\0') strcpy(reg.phone, "N/A");

    /* Payment only for Offline Paid Trainings */
    if (c->isOffline && c->regFee > 0.0) {
        printf("\n %sSelect Payment Method for BDT %.2f Offline Registration Fee:%s\n",
               CLR_TH_ACCENT, c->regFee, CLR_RESET);
        printf("   %s[1]%s bKash   %s[2]%s Nagad   %s[3]%s Rocket   %s[4]%s Visa/Mastercard\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_TH_PRIMARY, CLR_RESET,
               CLR_TH_PRIMARY, CLR_RESET, CLR_TH_PRIMARY, CLR_RESET);
        printf(" %sChoose payment method (1-4, 0 to cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        int pm = trnReadInt();
        if (pm <= 0) {
            printf("\n %s[Cancelled]: Training registration aborted.%s\n", CLR_DIM, CLR_RESET);
            pauseScreen();
            return;
        }
        if (pm == 1) strcpy(reg.payMethod, "bKash");
        else if (pm == 2) strcpy(reg.payMethod, "Nagad");
        else if (pm == 3) strcpy(reg.payMethod, "Rocket");
        else strcpy(reg.payMethod, "Visa/Card");

        char acc[30];
        printf(" Enter %s Account / Card Number: ", reg.payMethod);
        trnReadLine(acc, sizeof(acc));

        int otp = 1000 + (rand() % 9000);
        printf("\n %s[%s GATEWAY]%s Demo OTP Code: %s%d%s\n",
               CLR_TH_PRIMARY, reg.payMethod, CLR_RESET, CLR_BRIGHT_GREEN, otp, CLR_RESET);
        printf(" Enter 4-digit OTP (0 to cancel): ");
        if (trnReadInt() != otp) {
            printf("\n %s[Failed]: OTP mismatch. Registration cancelled.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }

        reg.feePaid = c->regFee;
        snprintf(reg.passId, sizeof(reg.passId), "TRN-OFF-%d", 1000 + (rand() % 8999));
    } else {
        strcpy(reg.payMethod, "FREE");
        reg.feePaid = 0.0;
        snprintf(reg.passId, sizeof(reg.passId), "TRN-ONL-%d", 1000 + (rand() % 8999));
    }

    strcpy(reg.completionStatus, "Enrolled");
    trnCurrentDate(reg.regDate, sizeof(reg.regDate));

    c->enrolledCount++;
    trnSaveCourses(list, count);

    FILE *rfp = fopen("sdrm_training_regs.txt", "a");
    if (rfp) {
        fprintf(rfp, "%s|%d|%s|%d|%s|%s|%s|%s|%.2f|%s|%s\n",
                reg.passId, reg.courseId, reg.courseTitle, reg.isOffline,
                reg.username, reg.fullName, reg.phone, reg.payMethod,
                reg.feePaid, reg.completionStatus, reg.regDate);
        fclose(rfp);
    }

    FILE *pfp = fopen("training_passes.txt", "a");
    if (pfp) {
        fprintf(pfp, "[%s] PASS: %s | Course: %s (%s) | Trainee: %s (%s) | Fee: %s (BDT %.2f)\n",
                reg.regDate, reg.passId, reg.courseTitle,
                c->isOffline ? "OFFLINE" : "ONLINE",
                reg.fullName, reg.phone, reg.payMethod, reg.feePaid);
        fclose(pfp);
    }

    trnAuditLog(reg.username, c->isOffline ? "Booked-Offline-Training" : "Enrolled-Online-Training", c->title);
    trnPrintPassReceipt(&reg, c);
    pauseScreen();
}

/* ---------------- MY ENROLLED TRAININGS & PASS LOOKUP ---------------- */
static void trnMyEnrollments(const char *username, const char *phone) {
    struct TrainingRegistration regs[TRN_MAX_REGS];
    int count = trnLoadRegs(regs, TRN_MAX_REGS);

    clearScreen();
    printHeaderBox("MY ENROLLED TRAININGS & CERTIFICATES",
                   "Track Your Online/Offline Passes & Completion Status");

    int myCount = 0;
    for (int i = 0; i < count; i++) {
        int match = 0;
        if (username && username[0] && trnStrCaseCmp(regs[i].username, username) == 0) match = 1;
        else if (phone && phone[0] && strcmp(regs[i].phone, phone) == 0) match = 1;
        if (!match) continue;

        myCount++;
        const char *stClr = (trnStrCaseCmp(regs[i].completionStatus, "Completed") == 0)
                            ? CLR_BRIGHT_GREEN : CLR_TH_ACCENT;
        printf(" %s%s%s | Course #%d: %s%s%s\n",
               CLR_TH_PRIMARY, regs[i].passId, CLR_RESET,
               regs[i].courseId, CLR_BRIGHT_WHITE, regs[i].courseTitle, CLR_RESET);
        printf("    Mode: %-7s | Fee: %s (BDT %.0f) | Status: %s[%s]%s | Date: %s\n",
               regs[i].isOffline ? "OFFLINE" : "ONLINE",
               regs[i].payMethod, regs[i].feePaid,
               stClr, regs[i].completionStatus, CLR_RESET, regs[i].regDate);
        printDivider(70);
    }

    if (myCount == 0) {
        printf(" %s[Info]: You have not enrolled in any training course yet.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" %sMark a completed course? Enter Course ID (0 to back):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int cid = trnReadInt();
    if (cid > 0) {
        int updated = 0;
        for (int i = 0; i < count; i++) {
            if (regs[i].courseId == cid && username && trnStrCaseCmp(regs[i].username, username) == 0) {
                strcpy(regs[i].completionStatus, "Completed");
                updated = 1;
                trnSaveRegs(regs, count);
                trnAuditLog(username, "Completed-Training", regs[i].courseTitle);
                printf("\n %s[Certified]: '%s' marked as Completed!%s\n",
                       CLR_BRIGHT_GREEN, regs[i].courseTitle, CLR_RESET);
                break;
            }
        }
        if (!updated) printf(" %s[Error]: Course #%d not found in your enrollments.%s\n", CLR_BRIGHT_RED, cid, CLR_RESET);
        pauseScreen();
    }
}

/* ---------------- ADMIN: LAUNCH / CUSTOMIZE / DELETE TRAININGS ---------------- */
static void trnAdminManageCourses(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin can manage training programs!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        struct TrainingProgram list[TRN_MAX_COURSES];
        int count = trnLoadCourses(list, TRN_MAX_COURSES);

        clearScreen();
        printHeaderBox("[ADMIN] HYBRID TRAINING LAUNCH & MANAGER",
                       "Launch Online (Free) or Offline (Paid Ticket) Training Programs");

        for (int i = 0; i < count; i++) {
            const char *stClr = (trnStrCaseCmp(list[i].status, "Active") == 0) ? CLR_BRIGHT_GREEN :
                                (trnStrCaseCmp(list[i].status, "Paused") == 0) ? CLR_TH_ACCENT : CLR_BRIGHT_RED;
            printf(" %sID:%d%s %-34s %s[%-6s]%s ",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET,
                   list[i].title, stClr, list[i].status, CLR_RESET);
            if (list[i].isOffline) printf("%sOFF %.0f%s", CLR_TH_ACCENT, list[i].regFee, CLR_RESET);
            else printf("%sONL FREE%s", CLR_BRIGHT_GREEN, CLR_RESET);
            printf(" (%d/%d)\n", list[i].enrolledCount, list[i].maxSeats);
        }
        printDivider(70);
        printf(" %s[1]%s %sLaunch New Training%s %s(Online Free / Offline Paid Ticket)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sCustomize Training%s  %s(Title / Mode / Fee / Venue / Seats)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sChange Course Status%s %s(Active / Paused / Closed)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[4]%s %sDelete a Training Program%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf("\n %s[0]%s %sBack to Training Academy%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = trnReadInt();

        if (choice == 1) {
            if (count >= TRN_MAX_COURSES) {
                printf("\n %s[Error]: Maximum training limit reached.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }
            struct TrainingProgram nt;
            int maxId = 400;
            for (int i = 0; i < count; i++) if (list[i].id > maxId) maxId = list[i].id;
            nt.id = maxId + 1;

            printf("\n %s--- LAUNCH NEW TRAINING PROGRAM ---%s\n", CLR_TH_ACCENT, CLR_RESET);
            printf(" Course Title: ");
            trnReadLine(nt.title, sizeof(nt.title));
            trnSanitize(nt.title);
            if (nt.title[0] == '\0') {
                printf(" %s[Cancelled]: Title cannot be empty.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Category (Flood / Dengue / Fire / First Aid / All-Hazard): ");
            trnReadLine(nt.category, sizeof(nt.category));
            trnSanitize(nt.category);
            if (nt.category[0] == '\0') strcpy(nt.category, "All-Hazard");

            printf(" Training Mode (1 = ONLINE [Auto FREE], 2 = OFFLINE [Paid Ticket/Reg Fee]): ");
            int mode = trnReadInt();
            if (mode == 2) {
                nt.isOffline = 1;
                printf(" Offline Ticket / Registration Fee (BDT, e.g. 300): ");
                nt.regFee = trnReadDouble();
                if (nt.regFee < 0) nt.regFee = 0.0;
                printf(" Physical Venue Address: ");
                trnReadLine(nt.locationOrLink, sizeof(nt.locationOrLink));
                trnSanitize(nt.locationOrLink);
                if (nt.locationOrLink[0] == '\0') strcpy(nt.locationOrLink, "SDRM Training Ground Dhaka");
            } else {
                nt.isOffline = 0;
                nt.regFee = 0.0;
                printf(" Online Meeting Platform / Link (e.g. Google Meet / Zoom link): ");
                trnReadLine(nt.locationOrLink, sizeof(nt.locationOrLink));
                trnSanitize(nt.locationOrLink);
                if (nt.locationOrLink[0] == '\0') strcpy(nt.locationOrLink, "Google Meet (Link sent on pass)");
            }

            printf(" Schedule Date & Time (e.g. 2026-12-30 07:00 PM): ");
            trnReadLine(nt.schedule, sizeof(nt.schedule));
            trnSanitize(nt.schedule);
            if (nt.schedule[0] == '\0') strcpy(nt.schedule, "2026-12-30 10:00 AM");

            printf(" Duration (e.g. 2 Hours / 2 Days): ");
            trnReadLine(nt.duration, sizeof(nt.duration));
            trnSanitize(nt.duration);
            if (nt.duration[0] == '\0') strcpy(nt.duration, "2 Hours");

            printf(" Max Seats (e.g. 100): ");
            nt.maxSeats = trnReadInt();
            if (nt.maxSeats <= 0) nt.maxSeats = 50;

            printf(" Short Syllabus / Description: ");
            trnReadLine(nt.description, sizeof(nt.description));
            trnSanitize(nt.description);
            if (nt.description[0] == '\0') strcpy(nt.description, "Hands-on disaster readiness & rescue training.");

            nt.enrolledCount = 0;
            strcpy(nt.status, "Active");
            list[count++] = nt;
            trnSaveCourses(list, count);
            trnAuditLog("Admin", "Launched-Training", nt.title);

            printf("\n %s[Success]: Course #%d '%s' (%s) is now LIVE!%s\n",
                   CLR_BRIGHT_GREEN, nt.id, nt.title,
                   nt.isOffline ? "OFFLINE PAID" : "ONLINE FREE", CLR_RESET);
            pauseScreen();

        } else if (choice == 2) {
            printf("\n Enter Course ID to Customize (0 to cancel): ");
            int tid = trnReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Course ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            char buf[120];
            printf("\n %s[Tip: Press ENTER to keep existing value]%s\n", CLR_DIM, CLR_RESET);

            printf(" Title [%s]: ", list[idx].title);
            trnReadLine(buf, sizeof(buf));
            if (buf[0]) { trnSanitize(buf); snprintf(list[idx].title, sizeof(list[idx].title), "%s", buf); }

            printf(" Schedule [%s]: ", list[idx].schedule);
            trnReadLine(buf, sizeof(buf));
            if (buf[0]) { trnSanitize(buf); snprintf(list[idx].schedule, sizeof(list[idx].schedule), "%s", buf); }

            printf(" Mode (1=Online FREE, 2=Offline PAID, Enter=Keep %s): ",
                   list[idx].isOffline ? "Offline" : "Online");
            trnReadLine(buf, sizeof(buf));
            if (buf[0] == '1') {
                list[idx].isOffline = 0;
                list[idx].regFee = 0.0;
            } else if (buf[0] == '2') {
                list[idx].isOffline = 1;
            }

            if (list[idx].isOffline) {
                printf(" Offline Ticket Fee BDT [%.0f]: ", list[idx].regFee);
                trnReadLine(buf, sizeof(buf));
                if (buf[0]) {
                    double f = atof(buf);
                    if (f >= 0) list[idx].regFee = f;
                }
            }

            printf(" %s [%s]: ", list[idx].isOffline ? "Venue" : "Meeting Link", list[idx].locationOrLink);
            trnReadLine(buf, sizeof(buf));
            if (buf[0]) { trnSanitize(buf); snprintf(list[idx].locationOrLink, sizeof(list[idx].locationOrLink), "%s", buf); }

            printf(" Max Seats [%d]: ", list[idx].maxSeats);
            trnReadLine(buf, sizeof(buf));
            if (buf[0]) {
                int s = atoi(buf);
                if (s > 0) list[idx].maxSeats = s;
            }

            trnSaveCourses(list, count);
            trnAuditLog("Admin", "Customized-Training", list[idx].title);
            printf("\n %s[Success]: Course #%d updated!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            pauseScreen();

        } else if (choice == 3) {
            printf("\n Enter Course ID to Change Status (0 to cancel): ");
            int tid = trnReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Course ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Select Status:  1. Active  |  2. Paused  |  3. Closed : ");
            int st = trnReadInt();
            if (st == 1) strcpy(list[idx].status, "Active");
            else if (st == 2) strcpy(list[idx].status, "Paused");
            else if (st == 3) strcpy(list[idx].status, "Closed");
            else { printf(" %sInvalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }

            trnSaveCourses(list, count);
            trnAuditLog("Admin", "Changed-Training-Status", list[idx].title);
            printf("\n %s[Success]: Course #%d is now '%s'!%s\n", CLR_BRIGHT_GREEN, tid, list[idx].status, CLR_RESET);
            pauseScreen();

        } else if (choice == 4) {
            printf("\n Enter Course ID to DELETE (0 to cancel): ");
            int tid = trnReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Course ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" %sConfirm delete '%s'? (1 = Yes, 0 = No):%s ", CLR_BRIGHT_RED, list[idx].title, CLR_RESET);
            if (trnReadInt() == 1) {
                char delName[60];
                strcpy(delName, list[idx].title);
                for (int i = idx; i < count - 1; i++) list[i] = list[i + 1];
                count--;
                trnSaveCourses(list, count);
                trnAuditLog("Admin", "Deleted-Training", delName);
                printf("\n %s[Success]: Training Course #%d deleted!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            }
            pauseScreen();
        }
    } while (choice != 0);
}

static void trnAdminRosterAndRevenue(int role) {
    if (role != 1) return;
    struct TrainingRegistration regs[TRN_MAX_REGS];
    int count = trnLoadRegs(regs, TRN_MAX_REGS);

    clearScreen();
    printHeaderBox("[ADMIN] TRAINING ENROLLMENTS & OFFLINE FEE REVENUE",
                   "Online Free Participants + Paid Offline Bootcamp Earnings");

    int onlineCnt = 0, offlineCnt = 0;
    double totalRev = 0.0;

    for (int i = 0; i < count; i++) {
        if (regs[i].isOffline) { offlineCnt++; totalRev += regs[i].feePaid; }
        else onlineCnt++;

        printf(" %s%s%s | %-16s (%s) | #%-3d %-22s | %-7s | BDT %-5.0f | [%s]\n",
               CLR_TH_PRIMARY, regs[i].passId, CLR_RESET,
               regs[i].fullName, regs[i].phone, regs[i].courseId,
               regs[i].courseTitle, regs[i].isOffline ? "OFFLINE" : "ONLINE",
               regs[i].feePaid, regs[i].completionStatus);
    }

    printDivider(70);
    printf(" Total Enrollments       : %s%d%s (Online Free: %d | Offline Paid: %d)\n",
           CLR_BRIGHT_WHITE, count, CLR_RESET, onlineCnt, offlineCnt);
    printf(" Offline Training Revenue: %sBDT %.2f%s\n", CLR_BRIGHT_GREEN, totalRev, CLR_RESET);
    pauseScreen();
}

/* ---------------- PUBLIC HYBRID TRAINING ACADEMY ROUTER ---------------- */
void trainingAcademyMenu(const char *username, const char *fullName, const char *phone, int role) {
    trnSeedAllData();
    int choice;

    do {
        struct TrainingProgram list[TRN_MAX_COURSES];
        int count = trnLoadCourses(list, TRN_MAX_COURSES);
        int onlCnt = 0, offCnt = 0;
        for (int i = 0; i < count; i++) {
            if (trnStrCaseCmp(list[i].status, "Active") == 0) {
                if (list[i].isOffline) offCnt++;
                else onlCnt++;
            }
        }

        clearScreen();
        printHeaderBox("VOLUNTEER HYBRID TRAINING ACADEMY",
                       "Online Courses (FREE)  |  Offline Practical Bootcamps (Paid Ticket)");
        printf(" %sLive Courses:%s %s%d Online (FREE)%s  |  %s%d Offline (Paid Ticket)%s\n",
               CLR_DIM, CLR_RESET,
               CLR_BRIGHT_GREEN, onlCnt, CLR_RESET,
               CLR_TH_ACCENT, offCnt, CLR_RESET);
        printDivider(70);

        printf(" %s[1]%s %sBrowse All Training Programs%s %s(Schedule, Venue/Link & Seats)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sEnroll / Book Training Seat%s  %s(Online Free / Offline Ticket)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sMy Enrolled Trainings & Certificates%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        if (role == 1) {
            printf(" %s[4]%s %s[Admin] Launch / Customize / Delete Trainings%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
            printf(" %s[5]%s %s[Admin] View Enrollment Roster & Offline Fee Revenue%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack to Volunteer Hub%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = trnReadInt();

        if (choice == 1) trnBrowseCourses(role == 1 ? 1 : 0);
        else if (choice == 2) trnEnrollCourse(username, fullName, phone);
        else if (choice == 3) trnMyEnrollments(username, phone);
        else if (choice == 4 && role == 1) trnAdminManageCourses(role);
        else if (choice == 5 && role == 1) trnAdminRosterAndRevenue(role);
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif /* TRAINING_V4_H */