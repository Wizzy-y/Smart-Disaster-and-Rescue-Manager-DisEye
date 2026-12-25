#ifndef CAMPAIGN_V4_H
#define CAMPAIGN_V4_H

/* =========================================================================
   SDRM v4.5 — PUBLIC CAMPAIGNS & EVENTS ENGINE (FREE + PAID TICKETS)
   Location: Main Menu (Landing Page + Central Dashboard)
   Data Files: sdrm_campaigns.txt, sdrm_campaign_regs.txt, campaign_passes.txt
   Public Entry Points:
     - cmpSeedAllData(void);
     - cmpGetTotalPaidRevenue(void);
     - campaignPortalMenu(const char *defaultName, const char *defaultPhone, int role);
   ========================================================================= */

#include "common.h"
#include <ctype.h>

#define CMP_MAX_ITEMS 60
#define CMP_MAX_REGS  300

struct PublicCampaign {
    int id;
    char title[55];
    char category[30];     /* Awareness, Fundraiser, Blood Drive, Charity Event, Cleanup */
    int isPaid;            /* 0 = Free, 1 = Paid */
    double ticketFee;      /* 0.0 for Free */
    char eventDate[28];    /* e.g. 2026-12-18 10:00 AM */
    char venue[55];
    char organizer[40];
    int maxSeats;
    int joinedCount;
    char status[16];       /* Active, Paused, Closed */
    char description[110];
};

struct CampaignRegistration {
    char passId[28];
    int campaignId;
    char campaignTitle[55];
    char participantName[50];
    char phone[25];
    char payMethod[20];    /* FREE / bKash / Nagad / Rocket / Visa-Card */
    double amountPaid;
    char regDate[20];
};

/* ---------------- SAFE ISOLATED HELPERS ---------------- */
static inline void cmpClearBuf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static inline int cmpReadInt(void) {
    int val;
    if (scanf("%d", &val) != 1) {
        cmpClearBuf();
        return -1;
    }
    cmpClearBuf();
    return val;
}

static inline double cmpReadDouble(void) {
    double val;
    if (scanf("%lf", &val) != 1) {
        cmpClearBuf();
        return -1.0;
    }
    cmpClearBuf();
    return val;
}

static inline void cmpReadLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) cmpClearBuf();
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

static inline void cmpSanitize(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|' || str[i] == ',') str[i] = ' ';
    }
}

static inline int cmpStrCaseCmp(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static inline void cmpCurrentDate(char *buf, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) strftime(buf, size, "%Y-%m-%d", t);
    else snprintf(buf, size, "2026-12-06");
}

static inline void cmpInitRand(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL) ^ 0x5A3C);
        seeded = 1;
    }
}

static void cmpAuditLog(const char *actor, const char *action, const char *detail) {
    char aBuf[40], msg[160];
    snprintf(aBuf, sizeof(aBuf), "%s", (actor && actor[0]) ? actor : "Citizen");
    snprintf(msg, sizeof(msg), "[CAMPAIGN] %s - %s", action, detail);
    cmpSanitize(aBuf);
    cmpSanitize(msg);
    logAuditEvent(aBuf, msg);
}

/* ---------------- FILE PERSISTENCE ---------------- */
static void cmpSaveCampaigns(const struct PublicCampaign list[], int count) {
    FILE *fp = fopen("sdrm_campaigns.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%d|%.2f|%s|%s|%s|%d|%d|%s|%s\n",
                list[i].id, list[i].title, list[i].category,
                list[i].isPaid, list[i].ticketFee, list[i].eventDate,
                list[i].venue, list[i].organizer, list[i].maxSeats,
                list[i].joinedCount, list[i].status, list[i].description);
    }
    fclose(fp);
}

static void cmpSeedAllData(void) {
    FILE *check = fopen("sdrm_campaigns.txt", "r");
    if (check != NULL) {
        fclose(check);
    } else {
        struct PublicCampaign seed[4] = {
            {101, "Dhaka Clean Drain & Dengue Rally", "Awareness", 0, 0.00,
             "2026-12-14 09:00 AM", "Mirpur-10 Circle to Shahbagh", "SDRM Youth Wing",
             200, 64, "Active", "Community rally to clear stagnant water & distribute Aedes prevention leaflets."},
            {102, "Campus Blood & Platelet Donation Camp", "Blood Drive", 0, 0.00,
             "2026-12-18 10:00 AM", "DIU Smart City Auditorium", "SDRM Health Squad",
             150, 52, "Active", "Free blood grouping, voluntary platelet donor signup & Dengue awareness desk."},
            {103, "Charity Acoustic Night for Sylhet Relief", "Charity Event", 1, 350.00,
             "2026-12-22 06:00 PM", "Rabindra Sarobar Dhanmondi", "SDRM Relief Coalition",
             300, 118, "Active", "Ticketed charity concert — net proceeds support winter blankets & flood shelters."},
            {104, "Fire Safety & Extinguisher Live Expo", "Awareness", 1, 200.00,
             "2026-12-27 03:00 PM", "TSC Open Ground Dhaka", "SDRM & Fire Volunteers",
             120, 41, "Active", "Hands-on fire drill demo, smoke mask kit included with entry pass."}
        };
        cmpSaveCampaigns(seed, 4);
    }

    FILE *rCheck = fopen("sdrm_campaign_regs.txt", "r");
    if (rCheck != NULL) {
        fclose(rCheck);
    } else {
        FILE *rfp = fopen("sdrm_campaign_regs.txt", "w");
        if (rfp) {
            fprintf(rfp, "CMP-FREE-3104|101|Dhaka Clean Drain & Dengue Rally|Tanvir Ahmed|01711-223344|FREE|0.00|2026-12-03\n");
            fprintf(rfp, "CMP-PAID-6219|103|Charity Acoustic Night for Sylhet Relief|Sadia Islam|01819-556677|bKash|350.00|2026-12-04\n");
            fprintf(rfp, "CMP-PAID-6285|104|Fire Safety & Extinguisher Live Expo|Mehedi Hasan|01911-665544|Nagad|200.00|2026-12-05\n");
            fclose(rfp);
        }
    }
}

static int cmpLoadCampaigns(struct PublicCampaign list[], int maxCount) {
    cmpSeedAllData();
    FILE *fp = fopen("sdrm_campaigns.txt", "r");
    if (!fp) return 0;

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%d|%54[^|]|%29[^|]|%d|%lf|%27[^|]|%54[^|]|%39[^|]|%d|%d|%15[^|]|%109[^\n]\n",
                  &list[count].id, list[count].title, list[count].category,
                  &list[count].isPaid, &list[count].ticketFee, list[count].eventDate,
                  list[count].venue, list[count].organizer, &list[count].maxSeats,
                  &list[count].joinedCount, list[count].status, list[count].description) == 12) {
        count++;
    }
    fclose(fp);
    return count;
}

static double cmpGetTotalPaidRevenue(void) {
    cmpSeedAllData();
    FILE *fp = fopen("sdrm_campaign_regs.txt", "r");
    if (!fp) return 0.0;

    struct CampaignRegistration r;
    double total = 0.0;
    while (fscanf(fp, "%27[^|]|%d|%54[^|]|%49[^|]|%24[^|]|%19[^|]|%lf|%19[^\n]\n",
                  r.passId, &r.campaignId, r.campaignTitle, r.participantName,
                  r.phone, r.payMethod, &r.amountPaid, r.regDate) == 8) {
        total += r.amountPaid;
    }
    fclose(fp);
    return total;
}

static void cmpPrintPassReceipt(const struct CampaignRegistration *r, const struct PublicCampaign *c) {
    clearScreen();
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("%s               SDRM OFFICIAL CAMPAIGN %s PASS                    %s\n",
           CLR_BOLD CLR_BRIGHT_WHITE, c->isPaid ? "TICKET" : "ENTRY ", CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  Pass / Ticket ID : %s%s%s\n", CLR_TH_ACCENT, r->passId, CLR_RESET);
    printf("  Status           : %s[ CONFIRMED ]%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printDivider(70);
    printf("  Campaign         : %s%s%s\n", CLR_BRIGHT_WHITE, c->title, CLR_RESET);
    printf("  Category         : %s\n", c->category);
    printf("  Date & Time      : %s\n", c->eventDate);
    printf("  Venue            : %s\n", c->venue);
    printf("  Organizer        : %s\n", c->organizer);
    printDivider(70);
    printf("  Participant      : %s%s%s (%s)\n", CLR_BRIGHT_WHITE, r->participantName, CLR_RESET, r->phone);
    if (c->isPaid) {
        printf("  Payment Method   : %s%s%s | Paid: %sBDT %.2f%s\n",
               CLR_TH_PRIMARY, r->payMethod, CLR_RESET, CLR_BRIGHT_GREEN, r->amountPaid, CLR_RESET);
    } else {
        printf("  Entry Fee        : %sFREE (No Payment Required)%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    }
    printDivider(70);
    printf("  %sPass saved to 'campaign_passes.txt'. Show this ID at check-in!%s\n", CLR_DIM, CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
}

/* ---------------- VIEW ONGOING CAMPAIGNS ---------------- */
static void cmpViewOngoing(int showAllForAdmin) {
    clearScreen();
    struct PublicCampaign list[CMP_MAX_ITEMS];
    int count = cmpLoadCampaigns(list, CMP_MAX_ITEMS);

    printHeaderBox(
        showAllForAdmin ? "ALL PUBLIC CAMPAIGNS (ADMIN VIEW)" : "ONGOING PUBLIC CAMPAIGNS & EVENTS",
        "Awareness Rallies, Blood Drives & Charity Events  |  Free & Paid"
    );

    int shown = 0;
    for (int i = 0; i < count; i++) {
        if (!showAllForAdmin && cmpStrCaseCmp(list[i].status, "Active") != 0) continue;
        shown++;

        int pct = (list[i].maxSeats > 0) ? (list[i].joinedCount * 100) / list[i].maxSeats : 0;
        if (pct > 100) pct = 100;

        printf(" %sID:%d%s %s%s%s  ",
               CLR_TH_PRIMARY, list[i].id, CLR_RESET,
               CLR_BRIGHT_WHITE, list[i].title, CLR_RESET);
        if (list[i].isPaid) {
            printf("%s[PAID - BDT %.0f]%s", CLR_TH_ACCENT, list[i].ticketFee, CLR_RESET);
        } else {
            printf("%s[FREE]%s", CLR_BRIGHT_GREEN, CLR_RESET);
        }
        if (showAllForAdmin) {
            const char *stClr = (cmpStrCaseCmp(list[i].status, "Active") == 0) ? CLR_BRIGHT_GREEN : CLR_BRIGHT_RED;
            printf(" %s[%s]%s", stClr, list[i].status, CLR_RESET);
        }
        printf("\n");
        printf("    Category : %-15s | Date : %s\n", list[i].category, list[i].eventDate);
        printf("    Venue    : %-28s | By: %s\n", list[i].venue, list[i].organizer);
        printf("    Details  : %s%s%s\n", CLR_DIM, list[i].description, CLR_RESET);
        printf("    Seats    : %3d / %-3d Joined  ", list[i].joinedCount, list[i].maxSeats);
        printProgressBar(pct, 16, 0);
        printf("\n");
        printDivider(70);
    }

    if (shown == 0) {
        printf("\n %s[Info]: No ongoing campaigns available right now.%s\n", CLR_DIM, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- JOIN CAMPAIGN (DETAILS + FREE/PAID FLOW) ---------------- */
static void cmpJoinCampaign(const char *defaultName, const char *defaultPhone) {
    clearScreen();
    cmpInitRand();

    struct PublicCampaign list[CMP_MAX_ITEMS];
    int count = cmpLoadCampaigns(list, CMP_MAX_ITEMS);

    printHeaderBox("JOIN AN ONGOING CAMPAIGN",
                   "Select a Campaign to View Full Event Details & Register");

    int activeCount = 0;
    for (int i = 0; i < count; i++) {
        if (cmpStrCaseCmp(list[i].status, "Active") != 0) continue;
        activeCount++;
        int seatsLeft = list[i].maxSeats - list[i].joinedCount;
        if (seatsLeft < 0) seatsLeft = 0;

        printf(" %sID:%d%s  %-38s ", CLR_TH_PRIMARY, list[i].id, CLR_RESET, list[i].title);
        if (list[i].isPaid) printf("%s[PAID %.0f BDT]%s", CLR_TH_ACCENT, list[i].ticketFee, CLR_RESET);
        else printf("%s[FREE]%s        ", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s(%d seats left)%s\n", CLR_DIM, seatsLeft, CLR_RESET);
    }

    if (activeCount == 0) {
        printf("\n %s[Info]: No active campaigns open for registration right now.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    printDivider(70);
    printf(" %sEnter Campaign ID to view details & join (0 to back):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int cid = cmpReadInt();
    if (cid <= 0) return;

    int idx = -1;
    for (int i = 0; i < count; i++) {
        if (list[i].id == cid && cmpStrCaseCmp(list[i].status, "Active") == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("\n %s[Error]: Active Campaign ID #%d not found.%s\n", CLR_BRIGHT_RED, cid, CLR_RESET);
        pauseScreen();
        return;
    }

    struct PublicCampaign *c = &list[idx];
    int seatsLeft = c->maxSeats - c->joinedCount;

    /* Show Full Event Details Screen */
    clearScreen();
    printHeaderBox("CAMPAIGN EVENT DETAILS", "Review Details Before Confirming Registration");
    printf("  Campaign ID  : %s#%d%s\n", CLR_TH_PRIMARY, c->id, CLR_RESET);
    printf("  Event Title  : %s%s%s\n", CLR_BRIGHT_WHITE, c->title, CLR_RESET);
    printf("  Category     : %s\n", c->category);
    printf("  Date & Time  : %s\n", c->eventDate);
    printf("  Venue        : %s\n", c->venue);
    printf("  Organizer    : %s\n", c->organizer);
    printf("  Seats Left   : %s%d%s / %d\n",
           (seatsLeft > 0 ? CLR_BRIGHT_GREEN : CLR_BRIGHT_RED), seatsLeft, CLR_RESET, c->maxSeats);
    if (c->isPaid) {
        printf("  Entry Type   : %sPAID TICKET — BDT %.2f%s\n", CLR_TH_ACCENT, c->ticketFee, CLR_RESET);
    } else {
        printf("  Entry Type   : %sFREE ENTRY (No Payment Needed)%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    }
    printDivider(70);
    printf("  About Event  : %s\n", c->description);
    printDivider(70);

    if (seatsLeft <= 0) {
        printf("\n %s[Full]: Sorry, all seats for this campaign are booked.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" %sProceed to join this campaign? (1 = Yes, 0 = Cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    if (cmpReadInt() != 1) return;

    struct CampaignRegistration reg;
    reg.campaignId = c->id;
    snprintf(reg.campaignTitle, sizeof(reg.campaignTitle), "%s", c->title);

    if (defaultName && defaultName[0]) {
        printf("\n Participant Full Name [Enter = %s]: ", defaultName);
    } else {
        printf("\n Participant Full Name: ");
    }
    cmpReadLine(reg.participantName, sizeof(reg.participantName));
    if (reg.participantName[0] == '\0' && defaultName && defaultName[0]) {
        snprintf(reg.participantName, sizeof(reg.participantName), "%s", defaultName);
    }
    cmpSanitize(reg.participantName);
    if (reg.participantName[0] == '\0') strcpy(reg.participantName, "Guest Citizen");

    if (defaultPhone && defaultPhone[0]) {
        printf(" Contact Phone [Enter = %s]: ", defaultPhone);
    } else {
        printf(" Contact Phone (e.g. 017XXXXXXXX): ");
    }
    cmpReadLine(reg.phone, sizeof(reg.phone));
    if (reg.phone[0] == '\0' && defaultPhone && defaultPhone[0]) {
        snprintf(reg.phone, sizeof(reg.phone), "%s", defaultPhone);
    }
    cmpSanitize(reg.phone);
    if (reg.phone[0] == '\0') strcpy(reg.phone, "N/A");

    /* Payment only if Paid Campaign */
    if (c->isPaid && c->ticketFee > 0.0) {
        printf("\n %sSelect Payment Method for BDT %.2f Ticket:%s\n", CLR_TH_ACCENT, c->ticketFee, CLR_RESET);
        printf("   %s[1]%s bKash   %s[2]%s Nagad   %s[3]%s Rocket   %s[4]%s Visa/Mastercard\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_TH_PRIMARY, CLR_RESET,
               CLR_TH_PRIMARY, CLR_RESET, CLR_TH_PRIMARY, CLR_RESET);
        printf(" %sChoose payment method (1-4, 0 to cancel):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        int pm = cmpReadInt();
        if (pm <= 0) {
            printf("\n %s[Cancelled]: Registration aborted.%s\n", CLR_DIM, CLR_RESET);
            pauseScreen();
            return;
        }
        if (pm == 1) strcpy(reg.payMethod, "bKash");
        else if (pm == 2) strcpy(reg.payMethod, "Nagad");
        else if (pm == 3) strcpy(reg.payMethod, "Rocket");
        else strcpy(reg.payMethod, "Visa/Card");

        char acc[30];
        printf(" Enter %s Account / Card Number: ", reg.payMethod);
        cmpReadLine(acc, sizeof(acc));

        int otp = 1000 + (rand() % 9000);
        printf("\n %s[%s GATEWAY]%s Demo OTP Code: %s%d%s\n",
               CLR_TH_PRIMARY, reg.payMethod, CLR_RESET, CLR_BRIGHT_GREEN, otp, CLR_RESET);
        printf(" Enter 4-digit OTP (0 to cancel): ");
        if (cmpReadInt() != otp) {
            printf("\n %s[Failed]: OTP did not match. Registration cancelled.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
            return;
        }

        reg.amountPaid = c->ticketFee;
        snprintf(reg.passId, sizeof(reg.passId), "CMP-PAID-%d", 1000 + (rand() % 8999));
    } else {
        strcpy(reg.payMethod, "FREE");
        reg.amountPaid = 0.0;
        snprintf(reg.passId, sizeof(reg.passId), "CMP-FREE-%d", 1000 + (rand() % 8999));
    }

    cmpCurrentDate(reg.regDate, sizeof(reg.regDate));

    /* Update seat count & save registration */
    c->joinedCount++;
    cmpSaveCampaigns(list, count);

    FILE *rfp = fopen("sdrm_campaign_regs.txt", "a");
    if (rfp) {
        fprintf(rfp, "%s|%d|%s|%s|%s|%s|%.2f|%s\n",
                reg.passId, reg.campaignId, reg.campaignTitle, reg.participantName,
                reg.phone, reg.payMethod, reg.amountPaid, reg.regDate);
        fclose(rfp);
    }

    FILE *pfp = fopen("campaign_passes.txt", "a");
    if (pfp) {
        fprintf(pfp, "[%s] PASS: %s | Event: %s | Name: %s (%s) | Pay: %s (BDT %.2f)\n",
                reg.regDate, reg.passId, reg.campaignTitle, reg.participantName,
                reg.phone, reg.payMethod, reg.amountPaid);
        fclose(pfp);
    }

    cmpAuditLog(reg.participantName, c->isPaid ? "Booked-Paid-Campaign" : "Joined-Free-Campaign", c->title);
    cmpPrintPassReceipt(&reg, c);
    pauseScreen();
}

/* ---------------- LOOKUP MY PASS / REGISTRATIONS ---------------- */
static void cmpLookupPass(void) {
    clearScreen();
    printHeaderBox("VERIFY MY CAMPAIGN PASS / TICKET", "Search by Pass ID, Name, or Phone Number");
    printf(" Enter Pass ID, Name, or Phone (or type 'all' to view all): ");
    char q[45];
    cmpReadLine(q, sizeof(q));
    if (q[0] == '\0') return;
    int showAll = (cmpStrCaseCmp(q, "all") == 0);

    FILE *fp = fopen("sdrm_campaign_regs.txt", "r");
    if (!fp) {
        printf("\n %s[Info]: No registrations found yet.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    struct CampaignRegistration r;
    int found = 0;
    printf("\n");
    printDivider(70);
    while (fscanf(fp, "%27[^|]|%d|%54[^|]|%49[^|]|%24[^|]|%19[^|]|%lf|%19[^\n]\n",
                  r.passId, &r.campaignId, r.campaignTitle, r.participantName,
                  r.phone, r.payMethod, &r.amountPaid, r.regDate) == 8) {
        if (showAll || strstr(r.passId, q) || strstr(r.phone, q) ||
            cmpStrCaseCmp(r.participantName, q) == 0) {
            found++;
            printf(" %s%s%s | Event #%d: %s%s%s\n",
                   CLR_TH_PRIMARY, r.passId, CLR_RESET,
                   r.campaignId, CLR_BRIGHT_WHITE, r.campaignTitle, CLR_RESET);
            printf("    Participant: %-20s | Phone: %-14s | Date: %s\n",
                   r.participantName, r.phone, r.regDate);
            printf("    Entry      : %s (BDT %.2f)\n", r.payMethod, r.amountPaid);
            printDivider(70);
        }
    }
    fclose(fp);

    if (!found) {
        printf(" %s[Info]: No pass matched '%s'.%s\n", CLR_DIM, q, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- ADMIN: LAUNCH / CUSTOMIZE / DELETE CAMPAIGNS ---------------- */
static void cmpAdminManage(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin can manage campaigns!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        struct PublicCampaign list[CMP_MAX_ITEMS];
        int count = cmpLoadCampaigns(list, CMP_MAX_ITEMS);

        clearScreen();
        printHeaderBox("[ADMIN] CAMPAIGN LAUNCH & MANAGEMENT CONSOLE",
                       "Launch Free/Paid Campaigns, Customize Details, or Delete");

        for (int i = 0; i < count; i++) {
            const char *stClr = (cmpStrCaseCmp(list[i].status, "Active") == 0) ? CLR_BRIGHT_GREEN :
                                (cmpStrCaseCmp(list[i].status, "Paused") == 0) ? CLR_TH_ACCENT : CLR_BRIGHT_RED;
            printf(" %sID:%d%s %-34s %s[%-6s]%s ",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET,
                   list[i].title, stClr, list[i].status, CLR_RESET);
            if (list[i].isPaid) printf("%sBDT %.0f%s", CLR_TH_ACCENT, list[i].ticketFee, CLR_RESET);
            else printf("%sFREE%s   ", CLR_BRIGHT_GREEN, CLR_RESET);
            printf(" (%d/%d)\n", list[i].joinedCount, list[i].maxSeats);
        }
        printDivider(70);
        printf(" %s[1]%s %sLaunch New Campaign%s %s(Free or Paid Ticket)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sCustomize Campaign Details%s %s(Title / Fee / Venue / Seats)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sChange Campaign Status%s %s(Active / Paused / Closed)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[4]%s %sDelete a Campaign%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf("\n %s[0]%s %sBack to Campaign Portal%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = cmpReadInt();

        if (choice == 1) {
            if (count >= CMP_MAX_ITEMS) {
                printf("\n %s[Error]: Maximum campaign limit reached.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }
            struct PublicCampaign nc;
            int maxId = 100;
            for (int i = 0; i < count; i++) if (list[i].id > maxId) maxId = list[i].id;
            nc.id = maxId + 1;

            printf("\n %s--- LAUNCH NEW PUBLIC CAMPAIGN ---%s\n", CLR_TH_ACCENT, CLR_RESET);
            printf(" Campaign Title: ");
            cmpReadLine(nc.title, sizeof(nc.title));
            cmpSanitize(nc.title);
            if (nc.title[0] == '\0') {
                printf(" %s[Cancelled]: Title cannot be empty.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Category (Awareness / Blood Drive / Charity Event / Cleanup / Relief): ");
            cmpReadLine(nc.category, sizeof(nc.category));
            cmpSanitize(nc.category);
            if (nc.category[0] == '\0') strcpy(nc.category, "Awareness");

            printf(" Campaign Type (1 = FREE, 2 = PAID Ticket): ");
            int tOpt = cmpReadInt();
            if (tOpt == 2) {
                nc.isPaid = 1;
                printf(" Ticket / Entry Fee (BDT): ");
                nc.ticketFee = cmpReadDouble();
                if (nc.ticketFee <= 0) { nc.isPaid = 0; nc.ticketFee = 0.0; }
            } else {
                nc.isPaid = 0;
                nc.ticketFee = 0.0;
            }

            printf(" Event Date & Time (e.g. 2026-12-30 10:00 AM): ");
            cmpReadLine(nc.eventDate, sizeof(nc.eventDate));
            cmpSanitize(nc.eventDate);
            if (nc.eventDate[0] == '\0') strcpy(nc.eventDate, "2026-12-30 10:00 AM");

            printf(" Venue / Location: ");
            cmpReadLine(nc.venue, sizeof(nc.venue));
            cmpSanitize(nc.venue);
            if (nc.venue[0] == '\0') strcpy(nc.venue, "Dhaka Central Ground");

            printf(" Organizer Name: ");
            cmpReadLine(nc.organizer, sizeof(nc.organizer));
            cmpSanitize(nc.organizer);
            if (nc.organizer[0] == '\0') strcpy(nc.organizer, "SDRM Central Team");

            printf(" Max Participant Seats (e.g. 150): ");
            nc.maxSeats = cmpReadInt();
            if (nc.maxSeats <= 0) nc.maxSeats = 100;

            printf(" Short Event Description: ");
            cmpReadLine(nc.description, sizeof(nc.description));
            cmpSanitize(nc.description);
            if (nc.description[0] == '\0') strcpy(nc.description, "Community disaster preparedness & support campaign.");

            nc.joinedCount = 0;
            strcpy(nc.status, "Active");
            list[count++] = nc;
            cmpSaveCampaigns(list, count);
            cmpAuditLog("Admin", "Launched-Campaign", nc.title);

            printf("\n %s[Success]: Campaign #%d '%s' (%s) is now LIVE!%s\n",
                   CLR_BRIGHT_GREEN, nc.id, nc.title, nc.isPaid ? "PAID" : "FREE", CLR_RESET);
            pauseScreen();

        } else if (choice == 2) {
            printf("\n Enter Campaign ID to Customize (0 to cancel): ");
            int tid = cmpReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Campaign ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            char buf[120];
            printf("\n %s[Tip: Press ENTER to keep existing value]%s\n", CLR_DIM, CLR_RESET);

            printf(" Title [%s]: ", list[idx].title);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) { cmpSanitize(buf); snprintf(list[idx].title, sizeof(list[idx].title), "%s", buf); }

            printf(" Date & Time [%s]: ", list[idx].eventDate);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) { cmpSanitize(buf); snprintf(list[idx].eventDate, sizeof(list[idx].eventDate), "%s", buf); }

            printf(" Venue [%s]: ", list[idx].venue);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) { cmpSanitize(buf); snprintf(list[idx].venue, sizeof(list[idx].venue), "%s", buf); }

            printf(" Ticket Fee BDT [%.0f — enter 0 for FREE]: ", list[idx].ticketFee);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) {
                double f = atof(buf);
                if (f <= 0) { list[idx].isPaid = 0; list[idx].ticketFee = 0.0; }
                else { list[idx].isPaid = 1; list[idx].ticketFee = f; }
            }

            printf(" Max Seats [%d]: ", list[idx].maxSeats);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) {
                int s = atoi(buf);
                if (s > 0) list[idx].maxSeats = s;
            }

            printf(" Description [%s]: ", list[idx].description);
            cmpReadLine(buf, sizeof(buf));
            if (buf[0]) { cmpSanitize(buf); snprintf(list[idx].description, sizeof(list[idx].description), "%s", buf); }

            cmpSaveCampaigns(list, count);
            cmpAuditLog("Admin", "Customized-Campaign", list[idx].title);
            printf("\n %s[Success]: Campaign #%d updated!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            pauseScreen();

        } else if (choice == 3) {
            printf("\n Enter Campaign ID to Change Status (0 to cancel): ");
            int tid = cmpReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Campaign ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Select Status:  1. Active  |  2. Paused  |  3. Closed : ");
            int st = cmpReadInt();
            if (st == 1) strcpy(list[idx].status, "Active");
            else if (st == 2) strcpy(list[idx].status, "Paused");
            else if (st == 3) strcpy(list[idx].status, "Closed");
            else { printf(" %sInvalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }

            cmpSaveCampaigns(list, count);
            cmpAuditLog("Admin", "Changed-Campaign-Status", list[idx].title);
            printf("\n %s[Success]: Campaign #%d is now '%s'!%s\n", CLR_BRIGHT_GREEN, tid, list[idx].status, CLR_RESET);
            pauseScreen();

        } else if (choice == 4) {
            printf("\n Enter Campaign ID to DELETE (0 to cancel): ");
            int tid = cmpReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Campaign ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" %sConfirm delete '%s'? (1 = Yes, 0 = No):%s ", CLR_BRIGHT_RED, list[idx].title, CLR_RESET);
            if (cmpReadInt() == 1) {
                char delName[55];
                strcpy(delName, list[idx].title);
                for (int i = idx; i < count - 1; i++) list[i] = list[i + 1];
                count--;
                cmpSaveCampaigns(list, count);
                cmpAuditLog("Admin", "Deleted-Campaign", delName);
                printf("\n %s[Success]: Campaign #%d deleted!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            }
            pauseScreen();
        }
    } while (choice != 0);
}

static void cmpAdminParticipantsReport(int role) {
    if (role != 1) return;
    clearScreen();
    printHeaderBox("[ADMIN] CAMPAIGN PARTICIPANTS & TICKET REVENUE",
                   "Complete Registration Log & Paid Event Earnings");

    FILE *fp = fopen("sdrm_campaign_regs.txt", "r");
    struct CampaignRegistration r;
    int totalRegs = 0, freeCount = 0, paidCount = 0;
    double paidRevenue = 0.0;

    if (fp) {
        while (fscanf(fp, "%27[^|]|%d|%54[^|]|%49[^|]|%24[^|]|%19[^|]|%lf|%19[^\n]\n",
                      r.passId, &r.campaignId, r.campaignTitle, r.participantName,
                      r.phone, r.payMethod, &r.amountPaid, r.regDate) == 8) {
            totalRegs++;
            if (r.amountPaid > 0.0) { paidCount++; paidRevenue += r.amountPaid; }
            else freeCount++;

            printf(" %s%s%s | %-18s (%s) | %-24s | %s (BDT %.0f)\n",
                   CLR_TH_PRIMARY, r.passId, CLR_RESET,
                   r.participantName, r.phone, r.campaignTitle, r.payMethod, r.amountPaid);
        }
        fclose(fp);
    }

    printDivider(70);
    printf(" Total Registrations : %s%d%s (Free: %d | Paid Tickets: %d)\n",
           CLR_BRIGHT_WHITE, totalRegs, CLR_RESET, freeCount, paidCount);
    printf(" Paid Ticket Revenue : %sBDT %.2f%s\n", CLR_BRIGHT_GREEN, paidRevenue, CLR_RESET);
    pauseScreen();
}

/* ---------------- PUBLIC CAMPAIGN PORTAL ROUTER ---------------- */
void campaignPortalMenu(const char *defaultName, const char *defaultPhone, int role) {
    cmpSeedAllData();
    int choice;

    do {
        struct PublicCampaign list[CMP_MAX_ITEMS];
        int count = cmpLoadCampaigns(list, CMP_MAX_ITEMS);
        int active = 0, freeCnt = 0, paidCnt = 0;
        for (int i = 0; i < count; i++) {
            if (cmpStrCaseCmp(list[i].status, "Active") == 0) {
                active++;
                if (list[i].isPaid) paidCnt++;
                else freeCnt++;
            }
        }

        clearScreen();
        printHeaderBox("PUBLIC CAMPAIGNS & COMMUNITY EVENTS",
                       "Awareness Drives, Blood Camps & Charity Events  |  Free & Paid");
        printf(" %sLive Events:%s Active: %s%d%s (%s%d Free%s | %s%d Paid%s)\n",
               CLR_DIM, CLR_RESET,
               CLR_BRIGHT_WHITE, active, CLR_RESET,
               CLR_BRIGHT_GREEN, freeCnt, CLR_RESET,
               CLR_TH_ACCENT, paidCnt, CLR_RESET);
        printDivider(70);

        printf(" %s[1]%s %sOngoing Campaigns%s %s(View All Active Events & Seats)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sJoin a Campaign%s   %s(Event Details -> Free Pass or Paid Ticket)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sVerify My Campaign Pass / Ticket ID%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        if (role == 1) {
            printf(" %s[4]%s %s[Admin] Launch / Customize / Delete Campaigns%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
            printf(" %s[5]%s %s[Admin] View Participants & Ticket Revenue%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack to Main Menu%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = cmpReadInt();

        if (choice == 1) cmpViewOngoing(role == 1 ? 1 : 0);
        else if (choice == 2) cmpJoinCampaign(defaultName, defaultPhone);
        else if (choice == 3) cmpLookupPass();
        else if (choice == 4 && role == 1) cmpAdminManage(role);
        else if (choice == 5 && role == 1) cmpAdminParticipantsReport(role);
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif /* CAMPAIGN_V4_H */