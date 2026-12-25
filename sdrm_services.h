#ifndef SDRM_SERVICES_H
#define SDRM_SERVICES_H

#include "common.h"
#include <ctype.h>

// =========================================================
// INTERNAL HELPERS (SAFE INPUT, SANITIZER & DATE/RAND)
// =========================================================
static inline void svcClearBuf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static inline int svcReadInt(void) {
    int val;
    if (scanf("%d", &val) != 1) {
        svcClearBuf();
        return -1;
    }
    svcClearBuf();
    return val;
}

static inline double svcReadDouble(void) {
    double val;
    if (scanf("%lf", &val) != 1) {
        svcClearBuf();
        return -1.0;
    }
    svcClearBuf();
    return val;
}

static inline void svcReadLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) svcClearBuf();
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

static inline void svcSanitize(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ',' || str[i] == '|') str[i] = ' ';
    }
}

static inline int svcStrCaseCmp(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static inline void svcCurrentDate(char *buf, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) {
        strftime(buf, size, "%Y-%m-%d", t);
    } else {
        snprintf(buf, size, "2026-12-06");
    }
}

static inline void svcInitRand(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

// =========================================================
// 1. DYNAMIC DONATION DRIVES & RELIEF PAYMENT GATEWAY
// =========================================================
#define SVC_MAX_DRIVES 50

struct DonationDrive {
    int id;
    char title[50];
    char description[110];
    double targetAmount;
    char deadline[20];
    char status[20]; /* Active, Paused, Closed, Completed */
};

struct DonationRecord {
    char txnId[32];
    char donor[50];
    char account[25];
    char method[20];
    char fund[50];
    double amount;
    char date[20];
};

static double svcGetRaisedForFund(const char *fundTitle);

static void svcSaveDrives(const struct DonationDrive list[], int count) {
    FILE *fp = fopen("sdrm_donation_drives.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%.2f|%s|%s\n",
                list[i].id, list[i].title, list[i].description,
                list[i].targetAmount, list[i].deadline, list[i].status);
    }
    fclose(fp);
}

static void svcSeedDrives(void) {
    FILE *check = fopen("sdrm_donation_drives.txt", "r");
    if (check != NULL) {
        fclose(check);
        return;
    }

    struct DonationDrive defaults[4] = {
        {1, "Flood Emergency Relief",   "Dry food, clean water & rescue boats for Sylhet and Feni", 100000.00, "2026-12-31", "Active"},
        {2, "Embankment Repair Fund",   "Emergency geo-bag dumping & dam reconstruction",            80000.00, "2026-12-31", "Active"},
        {3, "Medical & Dengue Aid",     "Platelet support, ORS saline & emergency hospital aid",     50000.00, "2026-12-25", "Active"},
        {4, "General Rescue Operations","24/7 volunteer gear, fuel & rapid relief reserve",          40000.00, "2027-01-15", "Active"}
    };
    svcSaveDrives(defaults, 4);
}

static int svcLoadDrives(struct DonationDrive list[], int maxCount) {
    svcSeedDrives();
    FILE *fp = fopen("sdrm_donation_drives.txt", "r");
    if (!fp) return 0;

    int count = 0, changed = 0;
    while (count < maxCount &&
           fscanf(fp, "%d|%49[^|]|%109[^|]|%lf|%19[^|]|%19[^\n]\n",
                  &list[count].id, list[count].title, list[count].description,
                  &list[count].targetAmount, list[count].deadline, list[count].status) == 6) {
        if (svcStrCaseCmp(list[count].status, "Active") == 0 && list[count].targetAmount > 0) {
            double raised = svcGetRaisedForFund(list[count].title);
            if (raised >= list[count].targetAmount - 0.005) {
                strcpy(list[count].status, "Completed");
                changed = 1;
            }
        }
        count++;
    }
    fclose(fp);
    if (changed) svcSaveDrives(list, count);
    return count;
}

static void svcSeedDonations(void) {
    svcSeedDrives();

    FILE *check = fopen("donations_pro.txt", "r");
    if (check != NULL) {
        fclose(check);
    } else {
        FILE *fp = fopen("donations_pro.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "SDRM-2026-4102,Faisal As-Sami Ovi,01711-XXXXXX,bKash,Embankment Repair Fund,15000.00,2026-11-24\n");
            fprintf(fp, "SDRM-2026-4118,DIU SWE Batch 46-H,01819-XXXXXX,Nagad,Flood Emergency Relief,35000.00,2026-11-26\n");
            fprintf(fp, "SDRM-2026-4145,Sajjad Hossain,01912-XXXXXX,Visa/Mastercard,Embankment Repair Fund,25000.00,2026-11-27\n");
            fprintf(fp, "SDRM-2026-4179,Anonymous Donor,01675-XXXXXX,Rocket,Medical & Dengue Aid,12500.00,2026-11-29\n");
            fprintf(fp, "SDRM-2026-4204,Dhaka Youth Volunteers,01755-XXXXXX,bKash,Flood Emergency Relief,22500.00,2026-12-01\n");
            fclose(fp);
        }
    }

    FILE *dCheck = fopen("disbursements.txt", "r");
    if (dCheck == NULL) {
        FILE *dfp = fopen("disbursements.txt", "w");
        if (dfp != NULL) {
            fprintf(dfp, "Embankment Repair Fund,Muhuri River Geo-bag Emergency Supply,28000.00,2026-11-28\n");
            fprintf(dfp, "Flood Emergency Relief,Sunamganj Dry Food & Water Packs (250 Families),32000.00,2026-11-30\n");
            fclose(dfp);
        }
    } else {
        fclose(dCheck);
    }
}

static double svcGetRaisedForFund(const char *fundTitle) {
    FILE *fp = fopen("donations_pro.txt", "r");
    if (!fp) return 0.0;
    struct DonationRecord r;
    double sum = 0.0;
    while (fscanf(fp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                  r.txnId, r.donor, r.account, r.method, r.fund, &r.amount, r.date) == 7) {
        if (svcStrCaseCmp(r.fund, fundTitle) == 0) {
            sum += r.amount;
        }
    }
    fclose(fp);
    return sum;
}

static void svcGetOverallStats(double *totalRaised, double *totalTarget, double *totalDisbursed,
                               int *activeDrives, int *txnCount) {
    *totalRaised = 0.0;
    *totalTarget = 0.0;
    *totalDisbursed = 0.0;
    *activeDrives = 0;
    *txnCount = 0;

    struct DonationDrive drives[SVC_MAX_DRIVES];
    int dCount = svcLoadDrives(drives, SVC_MAX_DRIVES);
    for (int i = 0; i < dCount; i++) {
        *totalTarget += drives[i].targetAmount;
        if (svcStrCaseCmp(drives[i].status, "Active") == 0) (*activeDrives)++;
    }

    FILE *fp = fopen("donations_pro.txt", "r");
    if (fp) {
        struct DonationRecord r;
        while (fscanf(fp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                      r.txnId, r.donor, r.account, r.method, r.fund, &r.amount, r.date) == 7) {
            *totalRaised += r.amount;
            (*txnCount)++;
        }
        fclose(fp);
    }

    FILE *dfp = fopen("disbursements.txt", "r");
    if (dfp) {
        char f[50], n[100], dt[20];
        double a;
        while (fscanf(dfp, " %49[^,],%99[^,],%lf,%19[^\n]\n", f, n, &a, dt) == 4) {
            *totalDisbursed += a;
        }
        fclose(dfp);
    }
}

static void svcMaskAccount(const char *raw, char *masked, size_t size) {
    size_t len = strlen(raw);
    if (len >= 9) {
        snprintf(masked, size, "%.5s-XXXX%s", raw, raw + len - 2);
    } else {
        snprintf(masked, size, "%s", raw);
    }
}

static void svcPrintDigitalReceipt(const struct DonationRecord *r) {
    clearScreen();
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("%s                 SDRM OFFICIAL DIGITAL MONEY RECEIPT                  %s\n", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
    printf("%s             Smart Disaster & Rescue Management (Bangladesh)          %s\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("  Transaction ID : %s%s%s\n", CLR_TH_ACCENT, r->txnId, CLR_RESET);
    printf("  Date           : %s\n", r->date);
    printf("  Status         : %s[ VERIFIED & COMPLETED ]%s\n", CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
    printDivider(70);
    printf("  Donor Name     : %s%s%s\n", CLR_BRIGHT_WHITE, r->donor, CLR_RESET);
    printf("  Payment Method : %s%s%s (%s)\n", CLR_TH_PRIMARY, r->method, CLR_RESET, r->account);
    printf("  Target Drive   : %s%s%s\n", CLR_BRIGHT_WHITE, r->fund, CLR_RESET);
    printf("  Amount Paid    : %sBDT %.2f%s\n", CLR_BOLD CLR_BRIGHT_GREEN, r->amount, CLR_RESET);
    printDivider(70);
    printf("  %sReceipt saved to 'donation_receipts.txt'. 100%% goes to relief ops!%s\n",
           CLR_DIM, CLR_RESET);
    printf("%s======================================================================%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
}

static void makeDonationGateway(const char *defaultName) {
    clearScreen();
    svcSeedDonations();
    svcInitRand();

    struct DonationDrive drives[SVC_MAX_DRIVES];
    int dCount = svcLoadDrives(drives, SVC_MAX_DRIVES);

    int activeIdx[SVC_MAX_DRIVES];
    int activeCount = 0;
    for (int i = 0; i < dCount; i++) {
        if (svcStrCaseCmp(drives[i].status, "Active") == 0) {
            activeIdx[activeCount++] = i;
        }
    }

    printHeaderBox("SDRM SECURE DONATION & PAYMENT GATEWAY",
                   "100% Transparent Relief  |  Choose an Active Fundraising Drive");

    if (activeCount == 0) {
        printf("\n %s[Info]: All active drives have reached their targets or are closed.%s\n",
               CLR_TH_ACCENT, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" %sStep 1: Select an Ongoing Fundraising Drive%s\n", CLR_TH_ACCENT, CLR_RESET);
    printDivider(70);
    for (int i = 0; i < activeCount; i++) {
        struct DonationDrive *d = &drives[activeIdx[i]];
        double raised = svcGetRaisedForFund(d->title);
        double rem = d->targetAmount - raised;
        if (rem < 0) rem = 0;
        int pct = (d->targetAmount > 0) ? (int)((raised / d->targetAmount) * 100.0) : 0;
        if (pct > 100) pct = 100;

        printf(" %s[%d]%s %s%-30s%s %s(Ends: %s)%s\n",
               CLR_TH_PRIMARY, i + 1, CLR_RESET,
               CLR_BRIGHT_WHITE, d->title, CLR_RESET,
               CLR_DIM, d->deadline, CLR_RESET);
        printf("     %s%s%s\n", CLR_DIM, d->description, CLR_RESET);
        printf("     Raised: %sBDT %.0f%s / %.0f (Remaining: BDT %.0f)  ",
               CLR_BRIGHT_GREEN, raised, CLR_RESET, d->targetAmount, rem);
        printProgressBar(pct, 12, 0);
        printf("\n");
    }
    printDivider(70);
    printf(" %sChoose drive (1-%d, 0 to cancel):%s ", CLR_BRIGHT_WHITE, activeCount, CLR_RESET);
    int fundChoice = svcReadInt();
    if (fundChoice < 1 || fundChoice > activeCount) {
        if (fundChoice != 0) {
            printf("\n %s[Cancelled]: Invalid drive selection.%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
        return;
    }

    struct DonationDrive *selectedDrive = &drives[activeIdx[fundChoice - 1]];
    double currentRaised = svcGetRaisedForFund(selectedDrive->title);
    double remaining = selectedDrive->targetAmount - currentRaised;

    if (remaining <= 0.005) {
        strcpy(selectedDrive->status, "Completed");
        svcSaveDrives(drives, dCount);
        printf("\n %s[Notice]: Target already completed for '%s'! No extra donation accepted.%s\n",
               CLR_BRIGHT_YELLOW, selectedDrive->title, CLR_RESET);
        pauseScreen();
        return;
    }

    struct DonationRecord rec;
    char rawAccount[30];
    snprintf(rec.fund, sizeof(rec.fund), "%s", selectedDrive->title);

    printf("\n %sStep 2: Select Payment Method%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf("   %s[1]%s bKash  %s(Mobile Banking)%s   %s[2]%s Nagad  %s(Mobile Banking)%s\n",
           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET,
           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET);
    printf("   %s[3]%s Rocket %s(DBBL Mobile)%s      %s[4]%s Card   %s(Visa / Mastercard)%s\n",
           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET,
           CLR_TH_PRIMARY, CLR_RESET, CLR_DIM, CLR_RESET);
    printf(" %sChoose payment method (1-4):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    int payChoice = svcReadInt();

    if (payChoice == 1) strcpy(rec.method, "bKash");
    else if (payChoice == 2) strcpy(rec.method, "Nagad");
    else if (payChoice == 3) strcpy(rec.method, "Rocket");
    else strcpy(rec.method, "Visa/Mastercard");

    printf("\n %sStep 3: Donor & Payment Details%s\n", CLR_TH_ACCENT, CLR_RESET);
    if (defaultName != NULL && defaultName[0] != '\0') {
        printf(" Donor Name (Enter = %s, or type 'anon' for Anonymous): ", defaultName);
    } else {
        printf(" Donor Name (Enter or 'anon' for Anonymous): ");
    }
    svcReadLine(rec.donor, sizeof(rec.donor));
    if (rec.donor[0] == '\0') {
        if (defaultName != NULL && defaultName[0] != '\0')
            snprintf(rec.donor, sizeof(rec.donor), "%s", defaultName);
        else
            strcpy(rec.donor, "Anonymous Donor");
    } else if (svcStrCaseCmp(rec.donor, "anon") == 0) {
        strcpy(rec.donor, "Anonymous Donor");
    } else if (svcStrCaseCmp(rec.donor, "me") == 0 && defaultName != NULL && defaultName[0] != '\0') {
        snprintf(rec.donor, sizeof(rec.donor), "%s", defaultName);
    }
    svcSanitize(rec.donor);

    if (payChoice == 4) {
        printf(" Card Number (last 4 digits or 16-digit mock): ");
    } else {
        printf(" %s Account Number (e.g. 017XXXXXXXX): ", rec.method);
    }
    svcReadLine(rawAccount, sizeof(rawAccount));
    svcSanitize(rawAccount);
    if (rawAccount[0] == '\0') strcpy(rawAccount, "01700-000000");
    svcMaskAccount(rawAccount, rec.account, sizeof(rec.account));

    printf(" Donation Amount (BDT) [Max Remaining: %.2f]: ", remaining);
    rec.amount = svcReadDouble();
    if (rec.amount <= 0) {
        printf("\n %s[Cancelled]: Invalid donation amount!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }
    if (rec.amount > remaining + 0.005) {
        printf("\n %s[Limit Exceeded]: Only BDT %.2f remaining to reach target for '%s'!%s\n",
               CLR_BRIGHT_YELLOW, remaining, selectedDrive->title, CLR_RESET);
        printf(" %sPlease enter an amount of BDT %.2f or less.%s\n", CLR_DIM, remaining, CLR_RESET);
        pauseScreen();
        return;
    }

    // Step 4: Simulated OTP Verification
    int otp = 1000 + (rand() % 9000);
    printf("\n");
    printDivider(70);
    printf(" %s[%s GATEWAY]%s Verification code sent to %s\n",
           CLR_TH_PRIMARY, rec.method, CLR_RESET, rec.account);
    printf(" %s[DEMO SMS OTP]%s Your 4-digit security code is: %s%d%s\n",
           CLR_TH_ACCENT, CLR_RESET, CLR_BOLD CLR_BRIGHT_GREEN, otp, CLR_RESET);
    printDivider(70);

    int verified = 0;
    for (int attempt = 1; attempt <= 3; attempt++) {
        printf(" Enter 4-digit OTP (Attempt %d/3, 0 to cancel): ", attempt);
        int userOtp = svcReadInt();
        if (userOtp == 0) {
            printf("\n %s[Cancelled]: Payment aborted by user.%s\n", CLR_DIM, CLR_RESET);
            pauseScreen();
            return;
        }
        if (userOtp == otp) {
            verified = 1;
            break;
        }
        printf(" %s[Error]: Incorrect OTP! Try again.%s\n", CLR_BRIGHT_RED, CLR_RESET);
    }

    if (!verified) {
        printf("\n %s[Failed]: Payment declined after 3 wrong OTP attempts.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf("\n %sProcessing %s transaction", CLR_TH_PRIMARY, rec.method);
    for (int i = 0; i < 6; i++) {
        printf(".");
        fflush(stdout);
        for (volatile long long d = 0; d < 65000000; d++);
    }
    printf(" %sAPPROVED!%s\n", CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);

    int txnNum = 5000 + (rand() % 4999);
    snprintf(rec.txnId, sizeof(rec.txnId), "SDRM-2026-%d", txnNum);
    svcCurrentDate(rec.date, sizeof(rec.date));

    FILE *fp = fopen("donations_pro.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s,%s,%s,%s,%s,%.2f,%s\n",
                rec.txnId, rec.donor, rec.account, rec.method, rec.fund, rec.amount, rec.date);
        fclose(fp);
    }

    FILE *rfp = fopen("donation_receipts.txt", "a");
    if (rfp != NULL) {
        fprintf(rfp, "[%s] TXN: %s | Donor: %s | Method: %s (%s) | Drive: %s | Amount: BDT %.2f\n",
                rec.date, rec.txnId, rec.donor, rec.method, rec.account, rec.fund, rec.amount);
        fclose(rfp);
    }

    int targetReachedNow = 0;
    if (currentRaised + rec.amount >= selectedDrive->targetAmount - 0.005) {
        strcpy(selectedDrive->status, "Completed");
        svcSaveDrives(drives, dCount);
        logAuditEvent("System", "Fundraising Drive Target Reached (Auto-Completed)");
        targetReachedNow = 1;
    }

    logAuditEvent(rec.donor, "Completed Verified Relief Donation");
    svcPrintDigitalReceipt(&rec);
    if (targetReachedNow) {
        printf("\n %s[TARGET ACHIEVED]: '%s' reached 100%% of its goal and is now [Completed]!%s\n",
               CLR_BOLD CLR_BRIGHT_GREEN, selectedDrive->title, CLR_RESET);
    }
    pauseScreen();
}

static void viewFundTransparency(void) {
    clearScreen();
    svcSeedDonations();

    double totalRaised = 0, totalTarget = 0, totalDisbursed = 0;
    int activeDrives = 0, txnCount = 0;
    svcGetOverallStats(&totalRaised, &totalTarget, &totalDisbursed, &activeDrives, &txnCount);

    int goalPct = (totalTarget > 0) ? (int)((totalRaised / totalTarget) * 100.0) : 0;
    if (goalPct > 100) goalPct = 100;
    double balance = totalRaised - totalDisbursed;
    if (balance < 0) balance = 0;

    printHeaderBox("LIVE RELIEF FUND TRANSPARENCY TRACKER",
                   "Dynamic Fundraising Drives  |  Verified Audit & Disbursements");

    printf("\n %sOVERALL FUNDRAISING PROGRESS (Combined Target: BDT %.0f)%s\n",
           CLR_TH_ACCENT, totalTarget, CLR_RESET);
    printf("   ");
    printProgressBar(goalPct, 36, 0);
    printf("\n\n");

    printf("   Total Donations Raised : %sBDT %10.2f%s  (%d Verified Transactions)\n",
           CLR_BOLD CLR_BRIGHT_GREEN, totalRaised, CLR_RESET, txnCount);
    printf("   Disbursed to Field Ops : %sBDT %10.2f%s\n",
           CLR_TH_ACCENT, totalDisbursed, CLR_RESET);
    printf("   Available Reserve Fund : %sBDT %10.2f%s\n",
           CLR_TH_PRIMARY, balance, CLR_RESET);

    printf("\n %sFUNDRAISING DRIVES BREAKDOWN:%s\n", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
    printDivider(70);

    struct DonationDrive drives[SVC_MAX_DRIVES];
    int dCount = svcLoadDrives(drives, SVC_MAX_DRIVES);
    for (int i = 0; i < dCount; i++) {
        double raised = svcGetRaisedForFund(drives[i].title);
        int pct = (drives[i].targetAmount > 0) ? (int)((raised / drives[i].targetAmount) * 100.0) : 0;
        if (pct > 100) pct = 100;

        const char *stClr = CLR_BRIGHT_GREEN;
        if (svcStrCaseCmp(drives[i].status, "Completed") == 0) stClr = CLR_BRIGHT_BLUE;
        else if (svcStrCaseCmp(drives[i].status, "Paused") == 0) stClr = CLR_TH_ACCENT;
        else if (svcStrCaseCmp(drives[i].status, "Closed") == 0) stClr = CLR_BRIGHT_RED;

        printf("  %s#%d%s %s%-26s%s %s[%-9s]%s %s(Ends: %s)%s\n",
               CLR_TH_PRIMARY, drives[i].id, CLR_RESET,
               CLR_BRIGHT_WHITE, drives[i].title, CLR_RESET,
               stClr, drives[i].status, CLR_RESET,
               CLR_DIM, drives[i].deadline, CLR_RESET);
        printf("     BDT %9.2f / %-9.0f  ", raised, drives[i].targetAmount);
        printProgressBar(pct, 18, 0);
        printf("\n");
    }

    printf("\n %sRECENT FIELD DISBURSEMENTS:%s\n", CLR_TH_ACCENT, CLR_RESET);
    printDivider(70);
    FILE *dfp = fopen("disbursements.txt", "r");
    char dFund[50], dNote[100], dDate[20];
    double dAmt;
    int disCount = 0;
    if (dfp != NULL) {
        while (fscanf(dfp, " %49[^,],%99[^,],%lf,%19[^\n]\n", dFund, dNote, &dAmt, dDate) == 4) {
            disCount++;
            printf("  %s[%s]%s BDT %-9.2f -> %s (%s)\n",
                   CLR_DIM, dDate, CLR_RESET, dAmt, dNote, dFund);
        }
        fclose(dfp);
    }
    if (disCount == 0) printf("  %sNo disbursements recorded yet.%s\n", CLR_DIM, CLR_RESET);
    pauseScreen();
}

static void viewDonationLedger(void) {
    clearScreen();
    svcSeedDonations();
    printHeaderBox("VERIFIED DONATION TRANSACTION LEDGER",
                   "Complete Payment Gateway Audit History");

    FILE *fp = fopen("donations_pro.txt", "r");
    struct DonationRecord r;
    int count = 0;
    double grandTotal = 0;

    if (fp != NULL) {
        while (fscanf(fp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                      r.txnId, r.donor, r.account, r.method, r.fund, &r.amount, r.date) == 7) {
            count++;
            grandTotal += r.amount;
            printf(" %s#%02d%s %s%-14s%s | %s%-18s%s | %sBDT %9.2f%s\n",
                   CLR_TH_PRIMARY, count, CLR_RESET,
                   CLR_TH_ACCENT, r.txnId, CLR_RESET,
                   CLR_BRIGHT_WHITE, r.donor, CLR_RESET,
                   CLR_BRIGHT_GREEN, r.amount, CLR_RESET);
            printf("     Via: %-15s (%s) | Drive: %-24s | %s\n",
                   r.method, r.account, r.fund, r.date);
            printDivider(70);
        }
        fclose(fp);
    }

    printf(" %sTotal Verified Records: %d  |  Grand Total: BDT %.2f%s\n",
           CLR_BOLD CLR_BRIGHT_GREEN, count, grandTotal, CLR_RESET);
    pauseScreen();
}

static void svcRenameFundInLedger(const char *oldTitle, const char *newTitle) {
    struct DonationRecord list[300];
    int count = 0;
    FILE *fp = fopen("donations_pro.txt", "r");
    if (!fp) return;
    while (count < 300 &&
           fscanf(fp, " %31[^,],%49[^,],%24[^,],%19[^,],%49[^,],%lf,%19[^\n]\n",
                  list[count].txnId, list[count].donor, list[count].account,
                  list[count].method, list[count].fund, &list[count].amount,
                  list[count].date) == 7) {
        if (svcStrCaseCmp(list[count].fund, oldTitle) == 0) {
            snprintf(list[count].fund, sizeof(list[count].fund), "%s", newTitle);
        }
        count++;
    }
    fclose(fp);

    fp = fopen("donations_pro.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%s,%s,%s,%.2f,%s\n",
                list[i].txnId, list[i].donor, list[i].account,
                list[i].method, list[i].fund, list[i].amount, list[i].date);
    }
    fclose(fp);
}

static void manageDonationDrivesAdmin(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin can manage fundraising drives!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        struct DonationDrive drives[SVC_MAX_DRIVES];
        int dCount = svcLoadDrives(drives, SVC_MAX_DRIVES);

        clearScreen();
        printHeaderBox("[ADMIN] MANAGE FUNDRAISING DRIVES",
                       "Launch, Customize, Pause/Close, or Delete Donation Drives");

        if (dCount == 0) {
            printf(" %sNo fundraising drives configured yet.%s\n", CLR_DIM, CLR_RESET);
        } else {
            for (int i = 0; i < dCount; i++) {
                double raised = svcGetRaisedForFund(drives[i].title);
                int pct = (drives[i].targetAmount > 0) ? (int)((raised / drives[i].targetAmount) * 100.0) : 0;
                if (pct > 100) pct = 100;

                const char *stClr = CLR_BRIGHT_GREEN;
                if (svcStrCaseCmp(drives[i].status, "Completed") == 0) stClr = CLR_BRIGHT_BLUE;
                else if (svcStrCaseCmp(drives[i].status, "Paused") == 0) stClr = CLR_TH_ACCENT;
                else if (svcStrCaseCmp(drives[i].status, "Closed") == 0) stClr = CLR_BRIGHT_RED;

                printf(" %sID:%d%s %s%-26s%s %s[%-9s]%s | Goal: %.0f | Ends: %s\n",
                       CLR_TH_PRIMARY, drives[i].id, CLR_RESET,
                       CLR_BRIGHT_WHITE, drives[i].title, CLR_RESET,
                       stClr, drives[i].status, CLR_RESET,
                       drives[i].targetAmount, drives[i].deadline);
                printf("      Raised: BDT %.0f  ", raised);
                printProgressBar(pct, 16, 0);
                printf("\n");
            }
        }
        printDivider(70);
        printf(" %s[1]%s %sLaunch New Fundraising Drive%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[2]%s %sCustomize Existing Drive%s %s(Title / Goal / Desc / Deadline)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sChange Drive Status%s %s(Active / Paused / Closed)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[4]%s %sDelete a Fundraising Drive%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf("\n %s[0]%s %sBack to Donation Portal%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = svcReadInt();

        if (choice == 1) {
            if (dCount >= SVC_MAX_DRIVES) {
                printf("\n %s[Error]: Maximum drive limit reached!%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }
            struct DonationDrive nd;
            int maxId = 0;
            for (int i = 0; i < dCount; i++) if (drives[i].id > maxId) maxId = drives[i].id;
            nd.id = maxId + 1;

            printf("\n %s--- LAUNCH NEW FUNDRAISING DRIVE ---%s\n", CLR_TH_ACCENT, CLR_RESET);
            printf(" Drive Title (e.g. Winter Blanket Relief): ");
            svcReadLine(nd.title, sizeof(nd.title));
            svcSanitize(nd.title);
            if (nd.title[0] == '\0') {
                printf(" %s[Cancelled]: Title cannot be empty.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Short Description / Purpose: ");
            svcReadLine(nd.description, sizeof(nd.description));
            svcSanitize(nd.description);
            if (nd.description[0] == '\0') strcpy(nd.description, "Emergency relief fundraising drive");

            printf(" Target Amount (BDT, e.g. 50000): ");
            nd.targetAmount = svcReadDouble();
            if (nd.targetAmount <= 0) nd.targetAmount = 50000.0;

            printf(" Deadline Date (e.g. 2026-12-31): ");
            svcReadLine(nd.deadline, sizeof(nd.deadline));
            svcSanitize(nd.deadline);
            if (nd.deadline[0] == '\0') strcpy(nd.deadline, "2026-12-31");

            strcpy(nd.status, "Active");
            drives[dCount++] = nd;
            svcSaveDrives(drives, dCount);
            logAuditEvent("Admin", "Launched New Donation Fundraising Drive");
            printf("\n %s[Success]: Fundraising Drive #%d '%s' is now LIVE!%s\n",
                   CLR_BRIGHT_GREEN, nd.id, nd.title, CLR_RESET);
            pauseScreen();

        } else if (choice == 2) {
            printf("\n Enter Drive ID to Customize (0 to cancel): ");
            int tid = svcReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < dCount; i++) if (drives[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Drive ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            char buf[120], oldTitle[50];
            strcpy(oldTitle, drives[idx].title);
            printf("\n %s[Tip: Press ENTER to keep existing value]%s\n", CLR_DIM, CLR_RESET);

            printf(" Title [%s]: ", drives[idx].title);
            svcReadLine(buf, sizeof(buf));
            if (buf[0] != '\0') {
                svcSanitize(buf);
                snprintf(drives[idx].title, sizeof(drives[idx].title), "%s", buf);
                svcRenameFundInLedger(oldTitle, drives[idx].title);
            }

            printf(" Description [%s]: ", drives[idx].description);
            svcReadLine(buf, sizeof(buf));
            if (buf[0] != '\0') {
                svcSanitize(buf);
                snprintf(drives[idx].description, sizeof(drives[idx].description), "%s", buf);
            }

            printf(" Target BDT [%.0f]: ", drives[idx].targetAmount);
            svcReadLine(buf, sizeof(buf));
            if (buf[0] != '\0') {
                double newGoal = atof(buf);
                if (newGoal > 0) {
                    drives[idx].targetAmount = newGoal;
                    if (svcStrCaseCmp(drives[idx].status, "Completed") == 0 &&
                        newGoal > svcGetRaisedForFund(drives[idx].title) + 0.005) {
                        strcpy(drives[idx].status, "Active");
                    }
                }
            }

            printf(" Deadline [%s]: ", drives[idx].deadline);
            svcReadLine(buf, sizeof(buf));
            if (buf[0] != '\0') {
                svcSanitize(buf);
                snprintf(drives[idx].deadline, sizeof(drives[idx].deadline), "%s", buf);
            }

            svcSaveDrives(drives, dCount);
            logAuditEvent("Admin", "Customized Donation Fundraising Drive");
            printf("\n %s[Success]: Drive #%d updated!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            pauseScreen();

        } else if (choice == 3) {
            printf("\n Enter Drive ID to Change Status (0 to cancel): ");
            int tid = svcReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < dCount; i++) if (drives[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Drive ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Select Status for '%s':  1. Active  |  2. Paused  |  3. Closed : ", drives[idx].title);
            int st = svcReadInt();
            if (st == 1) strcpy(drives[idx].status, "Active");
            else if (st == 2) strcpy(drives[idx].status, "Paused");
            else if (st == 3) strcpy(drives[idx].status, "Closed");
            else {
                printf(" %s[Error]: Invalid status choice.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }

            svcSaveDrives(drives, dCount);
            logAuditEvent("Admin", "Changed Donation Drive Status");
            printf("\n %s[Success]: Drive #%d is now '%s'!%s\n", CLR_BRIGHT_GREEN, tid, drives[idx].status, CLR_RESET);
            pauseScreen();

        } else if (choice == 4) {
            printf("\n Enter Drive ID to DELETE (0 to cancel): ");
            int tid = svcReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < dCount; i++) if (drives[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: Drive ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" %sConfirm delete '%s'? (1 = Yes, 0 = No):%s ", CLR_BRIGHT_RED, drives[idx].title, CLR_RESET);
            if (svcReadInt() == 1) {
                for (int i = idx; i < dCount - 1; i++) drives[i] = drives[i + 1];
                dCount--;
                svcSaveDrives(drives, dCount);
                logAuditEvent("Admin", "Deleted Donation Fundraising Drive");
                printf("\n %s[Success]: Fundraising Drive #%d deleted (past receipts preserved in audit ledger).%s\n",
                       CLR_BRIGHT_GREEN, tid, CLR_RESET);
            } else {
                printf("\n %s[Cancelled]: Drive was not deleted.%s\n", CLR_DIM, CLR_RESET);
            }
            pauseScreen();
        }
    } while (choice != 0);
}

static void allocateReliefFundAdmin(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin can allocate/disburse relief funds!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    clearScreen();
    svcSeedDonations();
    printHeaderBox("[ADMIN] ALLOCATE / DISBURSE RELIEF FUNDS",
                   "Log Transparent Relief & Embankment Repair Spending");

    struct DonationDrive drives[SVC_MAX_DRIVES];
    int dCount = svcLoadDrives(drives, SVC_MAX_DRIVES);

    char fund[50], note[100], dateStr[20];
    if (dCount > 0) {
        printf(" Select Source Drive:\n");
        for (int i = 0; i < dCount; i++) {
            printf("   %s[%d]%s %s\n", CLR_TH_PRIMARY, i + 1, CLR_RESET, drives[i].title);
        }
        printf(" Choice (1-%d): ", dCount);
        int fc = svcReadInt();
        if (fc >= 1 && fc <= dCount) {
            snprintf(fund, sizeof(fund), "%s", drives[fc - 1].title);
        } else {
            strcpy(fund, drives[0].title);
        }
    } else {
        strcpy(fund, "General Relief Fund");
    }

    printf(" Purpose / Location (e.g. Feni Geo-bag Purchase): ");
    svcReadLine(note, sizeof(note));
    svcSanitize(note);

    printf(" Amount Disbursed (BDT): ");
    double amt = svcReadDouble();
    if (amt <= 0) {
        printf("\n %s[Cancelled]: Invalid amount!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    svcCurrentDate(dateStr, sizeof(dateStr));
    FILE *fp = fopen("disbursements.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s,%s,%.2f,%s\n", fund, note, amt, dateStr);
        fclose(fp);
        logAuditEvent("Admin", "Disbursed Relief Funds");
        printf("\n %s[Success]: BDT %.2f disbursement logged transparently!%s\n",
               CLR_BRIGHT_GREEN, amt, CLR_RESET);
    }
    pauseScreen();
}

static void donationPortalMenu(const char *defaultName, int role) {
    svcSeedDonations();
    int choice;
    do {
        clearScreen();
        printHeaderBox("DONATION, RELIEF & PAYMENT GATEWAY PORTAL",
                       "bKash / Nagad / Rocket / Card  |  100% Relief Transparency");

        double totalRaised = 0, totalTarget = 0, totalDisbursed = 0;
        int activeDrives = 0, txnCount = 0;
        svcGetOverallStats(&totalRaised, &totalTarget, &totalDisbursed, &activeDrives, &txnCount);
        int pct = (totalTarget > 0) ? (int)((totalRaised / totalTarget) * 100.0) : 0;
        if (pct > 100) pct = 100;

        printf(" %sLive Relief:%s Drives: %s%d Active%s | Raised: %sBDT %.0f%s | Goal: ",
               CLR_DIM, CLR_RESET,
               CLR_BRIGHT_WHITE, activeDrives, CLR_RESET,
               CLR_BRIGHT_GREEN, totalRaised, CLR_RESET);
        printProgressBar(pct, 12, 0);
        printf("\n");
        printDivider(70);

        printf(" %s[1]%s %sMake a Donation%s %s(Ongoing Drives + OTP Digital Receipt)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sLive Fund Transparency & Drive Progress%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[3]%s %sView All Verified Donation Transactions%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        if (role == 1) {
            printf(" %s[4]%s %s[Admin] Launch / Customize / Delete Fundraising Drives%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
            printf(" %s[5]%s %s[Admin] Record Field Relief / Repair Disbursement%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        }
        printf("\n %s[0]%s %sBack%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = svcReadInt();

        if (choice == 1) makeDonationGateway(defaultName);
        else if (choice == 2) viewFundTransparency();
        else if (choice == 3) viewDonationLedger();
        else if (choice == 4 && role == 1) manageDonationDrivesAdmin(role);
        else if (choice == 5 && role == 1) allocateReliefFundAdmin(role);
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

// =========================================================
// 2. EMERGENCY SURVIVAL KIT CALCULATOR (CITIZEN UTILITY)
// =========================================================
static void survivalKitMenu(void) {
    clearScreen();
    printHeaderBox("EMERGENCY SURVIVAL KIT & GO-BAG CALCULATOR",
                   "Personalized Disaster Readiness Planner for Bangladeshi Families");

    int members, days, disasterType, medicalNeed;
    printf(" Total Family Members (e.g. 4): ");
    members = svcReadInt();
    if (members <= 0 || members > 50) {
        printf("\n %s[Error]: Please enter a valid number of family members (1-50).%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" Expected Emergency Duration in Days (e.g. 3, 5, 7): ");
    days = svcReadInt();
    if (days <= 0 || days > 30) days = 3;

    printf("\n Primary Disaster Risk:\n");
    printf("   %s[1]%s Flood / Flash Flood\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("   %s[2]%s Cyclone / Storm Surge\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("   %s[3]%s Fire / Urban Evacuation\n", CLR_TH_PRIMARY, CLR_RESET);
    printf(" %sEnter choice (1-3):%s ", CLR_BRIGHT_WHITE, CLR_RESET);
    disasterType = svcReadInt();

    printf("\n Any Infant, Elderly, or Chronic Patient in Family? (1 = Yes, 0 = No): ");
    medicalNeed = svcReadInt();

    double waterLiters = members * days * (medicalNeed == 1 ? 4.0 : 3.5);
    double dryFoodKg   = members * days * 0.6;
    int orsPacks       = members * days * 2;
    int puriTabs       = members * days * 4;
    int candles        = days * 3;
    int batteries      = (days <= 3) ? 4 : 8;
    int cashBDT        = members * days * 350;

    const char *dName = "Flood / Flash Flood";
    if (disasterType == 2) dName = "Cyclone / Storm Surge";
    else if (disasterType == 3) dName = "Fire / Urban Evacuation";

    clearScreen();
    printHeaderBox("YOUR PERSONALIZED SURVIVAL KIT CHECKLIST",
                   "Pack in a Waterproof Bag & Keep Near the Exit");

    printf(" %sProfile:%s %d Family Member(s) | %d Day(s) | Scenario: %s%s%s\n",
           CLR_BOLD, CLR_RESET, members, days, CLR_TH_ACCENT, dName, CLR_RESET);
    printDivider(70);

    printf(" %s[WATER & FOOD SUPPLIES]%s\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("  [ ] Drinking Water            : %s%.1f Liters%s (sealed bottles/jerrycans)\n",
           CLR_BRIGHT_GREEN, waterLiters, CLR_RESET);
    printf("  [ ] Dry Food (Chira/Muri/Bisc): %s%.1f kg%s (+ Jaggery / Dates)\n",
           CLR_BRIGHT_GREEN, dryFoodKg, CLR_RESET);
    printf("  [ ] Oral Saline (ORS Packets) : %s%d Packets%s\n",
           CLR_BRIGHT_GREEN, orsPacks, CLR_RESET);
    if (disasterType == 1 || disasterType == 2) {
        printf("  [ ] Water Purification Tablets: %s%d Tablets%s (Halotab / Chlorine)\n",
               CLR_BRIGHT_GREEN, puriTabs, CLR_RESET);
    }

    printf("\n %s[SAFETY, POWER & DOCUMENTS]%s\n", CLR_TH_ACCENT, CLR_RESET);
    printf("  [ ] Emergency Cash (Small Notes): %sBDT %d%s (ATMs/bKash may go offline)\n",
           CLR_BRIGHT_WHITE, cashBDT, CLR_RESET);
    printf("  [ ] Flashlight + Spare Cells    : 1 LED Torch + %d Batteries + %d Candles\n",
           batteries, candles);
    printf("  [ ] Power Bank (Fully Charged)  : Minimum 10,000 - 20,000 mAh\n");
    printf("  [ ] Waterproof Ziplock Bag      : NID, Academic Certs, Land Docs, Cash\n");
    printf("  [ ] Rescue Whistle & Rope       : 1 Whistle per person + 10m Nylon Rope\n");

    printf("\n %s[MEDICAL & SPECIAL GEAR]%s\n", CLR_TH_PRIMARY, CLR_RESET);
    printf("  [ ] First-Aid Kit               : Antiseptic, Bandages, Paracetamol, Gauze\n");
    if (medicalNeed == 1) {
        printf("  [ ] %sSPECIAL CARE ALERT%s         : 7-day backup of Insulin/BP/Asthma meds + Baby food\n",
               CLR_BOLD CLR_BRIGHT_RED, CLR_RESET);
    }
    if (disasterType == 1) {
        printf("  [ ] Flood Specific              : Mosquito Net/Coil, Rubber Boots, Life Jacket/Tube\n");
    } else if (disasterType == 2) {
        printf("  [ ] Cyclone Specific            : Battery Radio, Raincoats, Heavy Polythene Sheet\n");
    } else if (disasterType == 3) {
        printf("  [ ] Fire Specific               : Wet Cloth/N95 Smoke Masks, Burn Cream, Keys near door\n");
    }

    printDivider(70);
    printf(" Save this checklist to 'my_survival_kit.txt'? (1 = Yes, 0 = No): ");
    if (svcReadInt() == 1) {
        FILE *fp = fopen("my_survival_kit.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "=== SDRM PERSONALIZED SURVIVAL KIT ===\n");
            fprintf(fp, "Family Members: %d | Duration: %d Days | Scenario: %s\n\n", members, days, dName);
            fprintf(fp, "[ ] Drinking Water: %.1f Liters\n", waterLiters);
            fprintf(fp, "[ ] Dry Food (Chira/Muri/Biscuits): %.1f kg\n", dryFoodKg);
            fprintf(fp, "[ ] Oral Saline (ORS): %d packets\n", orsPacks);
            fprintf(fp, "[ ] Water Purification Tablets: %d tablets\n", puriTabs);
            fprintf(fp, "[ ] Emergency Cash: BDT %d\n", cashBDT);
            fprintf(fp, "[ ] Flashlight + %d Batteries + %d Candles + Power Bank\n", batteries, candles);
            fprintf(fp, "[ ] Waterproof Ziplock (NID, Certificates, Medical Prescriptions)\n");
            if (medicalNeed == 1) fprintf(fp, "[ ] PRIORITY: 7-Day Chronic Meds / Infant / Elderly Supplies\n");
            fclose(fp);
            printf("\n %s[Success]: Checklist saved to 'my_survival_kit.txt'!%s\n",
                   CLR_BRIGHT_GREEN, CLR_RESET);
        }
    }
    pauseScreen();
}

#endif