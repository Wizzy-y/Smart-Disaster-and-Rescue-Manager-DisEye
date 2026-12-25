#ifndef BUSINESS_V4_H
#define BUSINESS_V4_H

#include "common.h"
#include <ctype.h>

#define BIZ_MAX_CLIENTS 60

struct SaasClient {
    int id;
    char licenseKey[24];   /* e.g. SDRM-B2G-8101 */
    char orgName[55];      /* e.g. Dhaka North City Corp (DNCC) */
    char orgType[25];      /* B2G - City Corp / B2G - Upazila / B2B - NGO / B2B - University */
    char tier[25];         /* District Standard / NGO Pro / Enterprise Command */
    double annualFee;      /* BDT / Year */
    char contactInfo[40];
    char renewalDate[20];  /* YYYY-MM-DD */
    char status[16];       /* Active / Pending / Suspended / Expired */
};

/* ---------------- ISOLATED SAFE HELPERS ---------------- */
static inline void bizClearBuf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static inline int bizReadInt(void) {
    int val;
    if (scanf("%d", &val) != 1) {
        bizClearBuf();
        return -1;
    }
    bizClearBuf();
    return val;
}

static inline double bizReadDouble(void) {
    double val;
    if (scanf("%lf", &val) != 1) {
        bizClearBuf();
        return -1.0;
    }
    bizClearBuf();
    return val;
}

static inline void bizReadLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) bizClearBuf();
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

static inline void bizSanitize(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|' || str[i] == ',') str[i] = ' ';
    }
}

static inline int bizStrCaseCmp(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static inline void bizInitRand(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL) ^ 0x7E4D);
        seeded = 1;
    }
}

static void bizAuditLog(const char *action, const char *detail) {
    char msg[160];
    snprintf(msg, sizeof(msg), "[BUSINESS-SAAS] %s - %s", action, detail);
    bizSanitize(msg);
    logAuditEvent("Admin", msg);
}

/* ---------------- FILE PERSISTENCE ---------------- */
static void bizSaveClients(const struct SaasClient list[], int count) {
    FILE *fp = fopen("sdrm_saas_clients.txt", "w");
    if (!fp) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%s|%s|%s\n",
                list[i].id, list[i].licenseKey, list[i].orgName,
                list[i].orgType, list[i].tier, list[i].annualFee,
                list[i].contactInfo, list[i].renewalDate, list[i].status);
    }
    fclose(fp);
}

static void bizSeedAllData(void) {
    FILE *check = fopen("sdrm_saas_clients.txt", "r");
    if (check != NULL) {
        fclose(check);
        return;
    }

    struct SaasClient seed[4] = {
        {1, "SDRM-B2G-8101", "Dhaka North City Corp (DNCC)", "B2G - City Corp",
         "Enterprise Command", 350000.00, "ops@dncc.gov.bd", "2027-11-30", "Active"},
        {2, "SDRM-NGO-4209", "BRAC Humanitarian Response", "B2B - NGO",
         "NGO Pro", 180000.00, "relief@brac.net", "2027-10-15", "Active"},
        {3, "SDRM-B2G-8144", "Sylhet Sadar Upazila Admin", "B2G - Upazila",
         "District Standard", 120000.00, "uno.sylhet@gov.bd", "2027-09-20", "Active"},
        {4, "SDRM-EDU-3318", "DIU Campus Safety Command", "B2B - University",
         "NGO Pro", 95000.00, "safety@diu.edu.bd", "2027-12-01", "Active"}
    };
    bizSaveClients(seed, 4);
}

static int bizLoadClients(struct SaasClient list[], int maxCount) {
    bizSeedAllData();
    FILE *fp = fopen("sdrm_saas_clients.txt", "r");
    if (!fp) return 0;

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%d|%23[^|]|%54[^|]|%24[^|]|%24[^|]|%lf|%39[^|]|%19[^|]|%15[^\n]\n",
                  &list[count].id, list[count].licenseKey, list[count].orgName,
                  list[count].orgType, list[count].tier, &list[count].annualFee,
                  list[count].contactInfo, list[count].renewalDate, list[count].status) == 9) {
        count++;
    }
    fclose(fp);
    return count;
}

static double bizGetTotalSaasRevenue(void) {
    struct SaasClient list[BIZ_MAX_CLIENTS];
    int count = bizLoadClients(list, BIZ_MAX_CLIENTS);
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        if (bizStrCaseCmp(list[i].status, "Active") == 0) {
            total += list[i].annualFee;
        }
    }
    return total;
}

/* ---------------- VIEW ALL B2G/B2B SAAS CLIENTS ---------------- */
static void bizViewSaasClients(void) {
    clearScreen();
    struct SaasClient list[BIZ_MAX_CLIENTS];
    int count = bizLoadClients(list, BIZ_MAX_CLIENTS);

    printHeaderBox("B2G / B2B ANNUAL SAAS LICENSE DIRECTORY",
                   "City Corporations, Upazilas, NGOs & Campus Enterprise Clients");

    int activeCnt = 0;
    double activeArr = 0.0;

    for (int i = 0; i < count; i++) {
        int isAct = (bizStrCaseCmp(list[i].status, "Active") == 0);
        if (isAct) { activeCnt++; activeArr += list[i].annualFee; }

        const char *stClr = isAct ? CLR_BRIGHT_GREEN :
                            (bizStrCaseCmp(list[i].status, "Pending") == 0 ? CLR_TH_ACCENT : CLR_BRIGHT_RED);

        printf(" %sID:%d%s  %s%-32s%s  %s[%-9s]%s\n",
               CLR_TH_PRIMARY, list[i].id, CLR_RESET,
               CLR_BRIGHT_WHITE, list[i].orgName, CLR_RESET,
               stClr, list[i].status, CLR_RESET);
        printf("    Key: %s%-14s%s | Type: %-16s | Tier: %s\n",
               CLR_TH_ACCENT, list[i].licenseKey, CLR_RESET,
               list[i].orgType, list[i].tier);
        printf("    Fee: %sBDT %10.2f / yr%s | Renewal: %-10s | Contact: %s\n",
               CLR_BRIGHT_GREEN, list[i].annualFee, CLR_RESET,
               list[i].renewalDate, list[i].contactInfo);
        printDivider(70);
    }

    if (count == 0) {
        printf("\n %s[Info]: No SaaS licenses issued yet.%s\n", CLR_DIM, CLR_RESET);
    } else {
        printf(" %sActive Licenses:%s %d / %d   |   %sActive Annual Recurring Revenue (ARR):%s %sBDT %.2f%s\n",
               CLR_BRIGHT_WHITE, CLR_RESET, activeCnt, count,
               CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_GREEN, activeArr, CLR_RESET);
    }
    pauseScreen();
}

/* ---------------- ADMIN CRUD: ISSUE / CUSTOMIZE / STATUS / DELETE ---------------- */
static void bizManageSaasAdmin(void) {
    bizInitRand();
    int choice;

    do {
        struct SaasClient list[BIZ_MAX_CLIENTS];
        int count = bizLoadClients(list, BIZ_MAX_CLIENTS);

        clearScreen();
        printHeaderBox("[ADMIN] MANAGE B2G / B2B SAAS LICENSES",
                       "Issue Annual Licenses, Renew, Suspend, or Delete Accounts");

        for (int i = 0; i < count; i++) {
            const char *stClr = (bizStrCaseCmp(list[i].status, "Active") == 0) ? CLR_BRIGHT_GREEN :
                                (bizStrCaseCmp(list[i].status, "Pending") == 0) ? CLR_TH_ACCENT : CLR_BRIGHT_RED;
            printf(" %sID:%d%s %-30s | %-13s | BDT %9.0f | %s[%s]%s\n",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET,
                   list[i].orgName, list[i].licenseKey,
                   list[i].annualFee, stClr, list[i].status, CLR_RESET);
        }
        printDivider(70);
        printf(" %s[1]%s %sIssue New Annual SaaS License%s %s(Auto License Key)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sCustomize / Renew Existing License%s %s(Fee / Tier / Date)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[3]%s %sChange License Status%s %s(Active / Pending / Suspended / Expired)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[4]%s %sDelete SaaS License Record%s\n", CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf("\n %s[0]%s %sBack to Business Console%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = bizReadInt();

        if (choice == 1) {
            if (count >= BIZ_MAX_CLIENTS) {
                printf("\n %s[Error]: Maximum license capacity reached.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }
            struct SaasClient nc;
            int maxId = 0;
            for (int i = 0; i < count; i++) if (list[i].id > maxId) maxId = list[i].id;
            nc.id = maxId + 1;

            printf("\n %s--- ISSUE NEW ANNUAL SAAS LICENSE ---%s\n", CLR_TH_ACCENT, CLR_RESET);
            printf(" Organization / Agency Name (e.g. Chittagong City Corp): ");
            bizReadLine(nc.orgName, sizeof(nc.orgName));
            bizSanitize(nc.orgName);
            if (nc.orgName[0] == '\0') {
                printf(" %s[Cancelled]: Organization name cannot be empty.%s\n", CLR_BRIGHT_RED, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Organization Type:\n");
            printf("   [1] B2G - City Corp / Govt   [2] B2G - Upazila / District\n");
            printf("   [3] B2B - NGO / Relief       [4] B2B - University / Corporate\n");
            printf(" Choose type (1-4): ");
            int ot = bizReadInt();
            const char *prefix = "B2B";
            if (ot == 1) { strcpy(nc.orgType, "B2G - City Corp"); prefix = "B2G"; }
            else if (ot == 2) { strcpy(nc.orgType, "B2G - Upazila"); prefix = "B2G"; }
            else if (ot == 3) { strcpy(nc.orgType, "B2B - NGO"); prefix = "NGO"; }
            else { strcpy(nc.orgType, "B2B - University"); prefix = "EDU"; }

            printf("\n Select Annual Licensing Tier:\n");
            printf("   [1] District Standard   (Suggested: BDT 120,000 / yr)\n");
            printf("   [2] NGO / Campus Pro    (Suggested: BDT 180,000 / yr)\n");
            printf("   [3] Enterprise Command  (Suggested: BDT 350,000 / yr)\n");
            printf(" Choose tier (1-3): ");
            int tr = bizReadInt();
            double defaultFee = 120000.0;
            if (tr == 2) { strcpy(nc.tier, "NGO Pro"); defaultFee = 180000.0; }
            else if (tr == 3) { strcpy(nc.tier, "Enterprise Command"); defaultFee = 350000.0; }
            else { strcpy(nc.tier, "District Standard"); defaultFee = 120000.0; }

            printf(" Annual License Fee BDT [Enter = %.0f]: ", defaultFee);
            char feeBuf[30];
            bizReadLine(feeBuf, sizeof(feeBuf));
            if (feeBuf[0] != '\0' && atof(feeBuf) > 0) nc.annualFee = atof(feeBuf);
            else nc.annualFee = defaultFee;

            printf(" Contact Email / Phone: ");
            bizReadLine(nc.contactInfo, sizeof(nc.contactInfo));
            bizSanitize(nc.contactInfo);
            if (nc.contactInfo[0] == '\0') strcpy(nc.contactInfo, "contact@org.bd");

            printf(" License Renewal / Expiry Date (e.g. 2027-12-31): ");
            bizReadLine(nc.renewalDate, sizeof(nc.renewalDate));
            bizSanitize(nc.renewalDate);
            if (nc.renewalDate[0] == '\0') strcpy(nc.renewalDate, "2027-12-31");

            snprintf(nc.licenseKey, sizeof(nc.licenseKey), "SDRM-%s-%d", prefix, 1000 + (rand() % 8999));
            strcpy(nc.status, "Active");

            list[count++] = nc;
            bizSaveClients(list, count);
            bizAuditLog("Issued-SaaS-License", nc.orgName);

            printf("\n %s[Success]: License Issued!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            printf("   Client : %s  |  Key: %s%s%s  |  ARR: BDT %.2f\n",
                   nc.orgName, CLR_TH_ACCENT, nc.licenseKey, CLR_RESET, nc.annualFee);
            pauseScreen();

        } else if (choice == 2) {
            printf("\n Enter License ID to Customize / Renew (0 to cancel): ");
            int tid = bizReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: License ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            char buf[80];
            printf("\n %s[Tip: Press ENTER to keep existing value]%s\n", CLR_DIM, CLR_RESET);

            printf(" Organization Name [%s]: ", list[idx].orgName);
            bizReadLine(buf, sizeof(buf));
            if (buf[0]) { bizSanitize(buf); snprintf(list[idx].orgName, sizeof(list[idx].orgName), "%s", buf); }

            printf(" Tier [%s]: ", list[idx].tier);
            bizReadLine(buf, sizeof(buf));
            if (buf[0]) { bizSanitize(buf); snprintf(list[idx].tier, sizeof(list[idx].tier), "%s", buf); }

            printf(" Annual Fee BDT [%.0f]: ", list[idx].annualFee);
            bizReadLine(buf, sizeof(buf));
            if (buf[0] && atof(buf) > 0) list[idx].annualFee = atof(buf);

            printf(" Renewal Date [%s]: ", list[idx].renewalDate);
            bizReadLine(buf, sizeof(buf));
            if (buf[0]) { bizSanitize(buf); snprintf(list[idx].renewalDate, sizeof(list[idx].renewalDate), "%s", buf); }

            printf(" Contact Info [%s]: ", list[idx].contactInfo);
            bizReadLine(buf, sizeof(buf));
            if (buf[0]) { bizSanitize(buf); snprintf(list[idx].contactInfo, sizeof(list[idx].contactInfo), "%s", buf); }

            bizSaveClients(list, count);
            bizAuditLog("Updated-SaaS-License", list[idx].orgName);
            printf("\n %s[Success]: License #%d updated!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            pauseScreen();

        } else if (choice == 3) {
            printf("\n Enter License ID to Change Status (0 to cancel): ");
            int tid = bizReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: License ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" Select Status:  1. Active  |  2. Pending  |  3. Suspended  |  4. Expired : ");
            int st = bizReadInt();
            if (st == 1) strcpy(list[idx].status, "Active");
            else if (st == 2) strcpy(list[idx].status, "Pending");
            else if (st == 3) strcpy(list[idx].status, "Suspended");
            else if (st == 4) strcpy(list[idx].status, "Expired");
            else { printf(" %sInvalid choice.%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); continue; }

            bizSaveClients(list, count);
            bizAuditLog("Changed-SaaS-Status", list[idx].orgName);
            printf("\n %s[Success]: License #%d is now '%s'!%s\n", CLR_BRIGHT_GREEN, tid, list[idx].status, CLR_RESET);
            pauseScreen();

        } else if (choice == 4) {
            printf("\n Enter License ID to DELETE (0 to cancel): ");
            int tid = bizReadInt();
            if (tid <= 0) continue;

            int idx = -1;
            for (int i = 0; i < count; i++) if (list[i].id == tid) { idx = i; break; }
            if (idx == -1) {
                printf(" %s[Error]: License ID #%d not found.%s\n", CLR_BRIGHT_RED, tid, CLR_RESET);
                pauseScreen();
                continue;
            }

            printf(" %sConfirm delete license for '%s'? (1 = Yes, 0 = No):%s ", CLR_BRIGHT_RED, list[idx].orgName, CLR_RESET);
            if (bizReadInt() == 1) {
                char delName[55];
                strcpy(delName, list[idx].orgName);
                for (int i = idx; i < count - 1; i++) list[i] = list[i + 1];
                count--;
                bizSaveClients(list, count);
                bizAuditLog("Deleted-SaaS-License", delName);
                printf("\n %s[Success]: License #%d deleted!%s\n", CLR_BRIGHT_GREEN, tid, CLR_RESET);
            }
            pauseScreen();
        }
    } while (choice != 0);
}

/* ---------------- UNIFIED ETHICAL REVENUE & SUSTAINABILITY DASHBOARD ---------------- */
static void bizViewRevenueDashboard(void) {
    clearScreen();
    bizSeedAllData();

    double saasRev     = bizGetTotalSaasRevenue();
    double campaignRev = cmpGetTotalPaidRevenue();
    double trainingRev = trnGetTotalOfflineRevenue();
    double totalOpRev  = saasRev + campaignRev + trainingRev;

    double reliefRaised = 0.0, reliefTarget = 0.0, reliefDisbursed = 0.0;
    int activeDrives = 0, donationTxns = 0;
    svcGetOverallStats(&reliefRaised, &reliefTarget, &reliefDisbursed, &activeDrives, &donationTxns);
    double reliefBalance = reliefRaised - reliefDisbursed;
    if (reliefBalance < 0) reliefBalance = 0;

    int pSaas = (totalOpRev > 0) ? (int)((saasRev     / totalOpRev) * 100.0) : 0;
    int pCmp  = (totalOpRev > 0) ? (int)((campaignRev / totalOpRev) * 100.0) : 0;
    int pTrn  = (totalOpRev > 0) ? (int)((trainingRev / totalOpRev) * 100.0) : 0;

    printHeaderBox("SDRM FINANCIAL & SUSTAINABILITY DASHBOARD",
                   "Ethical Split: Platform Operating Revenue vs 100% Victim Relief Funds");

    printf("\n %s[A] PLATFORM OPERATING REVENUE (SUSTAINABILITY ENGINE)%s\n", CLR_TH_ACCENT, CLR_RESET);
    printDivider(70);
    printf("  1. B2G / B2B Annual SaaS Licensing : %sBDT %10.2f%s  ", CLR_BRIGHT_GREEN, saasRev, CLR_RESET);
    printProgressBar(pSaas, 14, 0);
    printf("\n");
    printf("  2. Paid Public Campaigns (Tickets) : %sBDT %10.2f%s  ", CLR_BRIGHT_GREEN, campaignRev, CLR_RESET);
    printProgressBar(pCmp, 14, 0);
    printf("\n");
    printf("  3. Offline Training Bootcamps      : %sBDT %10.2f%s  ", CLR_BRIGHT_GREEN, trainingRev, CLR_RESET);
    printProgressBar(pTrn, 14, 0);
    printf("\n");
    printDivider(70);
    printf("  %sTOTAL OPERATING REVENUE            : BDT %10.2f%s\n",
           CLR_BOLD CLR_BRIGHT_GREEN, totalOpRev, CLR_RESET);

    printf("\n %s[B] 100%% VICTIM RELIEF TRUST (STRICTLY SEPARATE — 0%% PLATFORM CUT)%s\n",
           CLR_TH_PRIMARY, CLR_RESET);
    printDivider(70);
    printf("  * Total Relief Donations Raised    : %sBDT %10.2f%s (%d txns, %d active drives)\n",
           CLR_BRIGHT_WHITE, reliefRaised, CLR_RESET, donationTxns, activeDrives);
    printf("  * Disbursed to Field Operations    : %sBDT %10.2f%s\n", CLR_TH_ACCENT, reliefDisbursed, CLR_RESET);
    printf("  * Available Relief Reserve Balance : %sBDT %10.2f%s\n", CLR_BRIGHT_GREEN, reliefBalance, CLR_RESET);
    printDivider(70);
    printf(" %s[ETHICAL POLICY]:%s Emergency SOS, Shelters, DisEye AI & Online Trainings remain 100%% FREE.\n",
           CLR_BRIGHT_WHITE, CLR_RESET);
    pauseScreen();
}

/* ---------------- EXPORT PURE-C FINANCIAL & SAAS TXT REPORT ---------------- */
static void bizExportFinancialReport(void) {
    clearScreen();
    bizSeedAllData();

    double saasRev     = bizGetTotalSaasRevenue();
    double campaignRev = cmpGetTotalPaidRevenue();
    double trainingRev = trnGetTotalOfflineRevenue();
    double totalOpRev  = saasRev + campaignRev + trainingRev;

    double reliefRaised = 0.0, reliefTarget = 0.0, reliefDisbursed = 0.0;
    int activeDrives = 0, donationTxns = 0;
    svcGetOverallStats(&reliefRaised, &reliefTarget, &reliefDisbursed, &activeDrives, &donationTxns);
    double reliefBalance = reliefRaised - reliefDisbursed;
    if (reliefBalance < 0) reliefBalance = 0;

    struct SaasClient list[BIZ_MAX_CLIENTS];
    int count = bizLoadClients(list, BIZ_MAX_CLIENTS);

    FILE *fp = fopen("sdrm_sustainability_report.txt", "w");
    if (!fp) {
        printf("\n %s[Error]: Could not create sdrm_sustainability_report.txt!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    fprintf(fp, "========================================================================\n");
    fprintf(fp, "        SDRM v4.5 - FINANCIAL & SUSTAINABILITY SUMMARY REPORT\n");
    fprintf(fp, "  Ethical Split: Operating Revenue Strictly Isolated from Relief Funds\n");
    fprintf(fp, "========================================================================\n\n");

    fprintf(fp, "[A] PLATFORM OPERATING REVENUE (SUSTAINABILITY ENGINE)\n");
    fprintf(fp, "------------------------------------------------------------------------\n");
    fprintf(fp, "  1. B2G / B2B Annual SaaS ARR       : BDT %12.2f\n", saasRev);
    fprintf(fp, "  2. Paid Public Campaigns (Tickets) : BDT %12.2f\n", campaignRev);
    fprintf(fp, "  3. Offline Training Bootcamps      : BDT %12.2f\n", trainingRev);
    fprintf(fp, "  ----------------------------------------------------------------------\n");
    fprintf(fp, "  TOTAL OPERATING REVENUE            : BDT %12.2f\n\n", totalOpRev);

    fprintf(fp, "[B] 100%% VICTIM RELIEF TRUST (0%% PLATFORM CUT)\n");
    fprintf(fp, "------------------------------------------------------------------------\n");
    fprintf(fp, "  Total Relief Donations Raised      : BDT %12.2f (%d txns, %d active drives)\n",
            reliefRaised, donationTxns, activeDrives);
    fprintf(fp, "  Disbursed to Field Operations      : BDT %12.2f\n", reliefDisbursed);
    fprintf(fp, "  Available Relief Reserve Balance   : BDT %12.2f\n\n", reliefBalance);

    fprintf(fp, "[C] B2G / B2B ANNUAL SAAS LICENSE PORTFOLIO\n");
    fprintf(fp, "------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "#%-2d | %-14s | %-28s | %-16s | BDT %10.2f | %s [%s]\n",
                list[i].id, list[i].licenseKey, list[i].orgName,
                list[i].tier, list[i].annualFee, list[i].renewalDate, list[i].status);
    }

    fprintf(fp, "\n------------------------------------------------------------------------\n");
    fprintf(fp, "POLICY: Emergency SOS, Alerts, DisEye AI & Online Training are 100%% FREE.\n");
    fprintf(fp, "========================================================================\n");
    fclose(fp);

    bizAuditLog("Exported-TXT-Report", "sdrm_sustainability_report.txt");
    printHeaderBox("FINANCIAL & SUSTAINABILITY REPORT EXPORTED",
                   "File Saved: sdrm_sustainability_report.txt");
    printf(" %s[Success]: Text report generated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("   Operating Revenue : %sBDT %.2f%s\n", CLR_BRIGHT_GREEN, totalOpRev, CLR_RESET);
    printf("   100%% Relief Trust : %sBDT %.2f%s\n", CLR_TH_PRIMARY, reliefRaised, CLR_RESET);
    printf("\n Open 'sdrm_sustainability_report.txt' now? (1 = Yes, 0 = No): ");
    if (bizReadInt() == 1) {
#ifdef _WIN32
        system("start \"\" \"sdrm_sustainability_report.txt\"");
#endif
    }
    pauseScreen();
}

/* ---------------- ADMIN BUSINESS CONSOLE ROUTER ---------------- */
void businessConsoleMenu(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n %s[Access Denied]: Only Admin can access Business & SaaS Licensing!%s\n",
               CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    bizSeedAllData();
    int choice;

    do {
        double saasRev = bizGetTotalSaasRevenue();
        double opRev   = saasRev + cmpGetTotalPaidRevenue() + trnGetTotalOfflineRevenue();

        clearScreen();
        printHeaderBox("[ADMIN] B2G / B2B SAAS & SUSTAINABILITY CONSOLE",
                       "Annual Enterprise Licensing, Ethical Revenue Split & TXT Export");
        printf(" %sLive Financials:%s SaaS ARR: %sBDT %.0f%s | Total Operating Revenue: %sBDT %.0f%s\n",
               CLR_DIM, CLR_RESET,
               CLR_TH_ACCENT, saasRev, CLR_RESET,
               CLR_BRIGHT_GREEN, opRev, CLR_RESET);
        printDivider(70);

        printf(" %s[1]%s %sUnified Revenue & Sustainability Dashboard%s %s(Operating vs Relief)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[2]%s %sView B2G / B2B Annual SaaS License Directory%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[3]%s %sIssue / Customize / Renew / Delete SaaS Licenses%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf(" %s[4]%s %sExport Financial & Sustainability Report%s %s(TXT File)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf("\n %s[0]%s %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        choice = bizReadInt();

        if (choice == 1) bizViewRevenueDashboard();
        else if (choice == 2) bizViewSaasClients();
        else if (choice == 3) bizManageSaasAdmin();
        else if (choice == 4) bizExportFinancialReport();
        else if (choice != 0) {
            printf("\n %s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

#endif /* BUSINESS_V4_H */