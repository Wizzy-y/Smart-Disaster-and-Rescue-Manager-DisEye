#ifndef OVI_H
#define OVI_H

#include "common.h"
#include "md5.h"
#include "sdrm_pro.h"
#include <ctype.h>

// =========================================================
// INTERNAL HELPERS: SANITIZER, BUFFER, PRIORITY & SEEDER
// =========================================================
static inline void oviSanitize(char *str) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ',' || str[i] == '\r' || str[i] == '\n') str[i] = ' ';
    }
}

static inline void oviClearBuf(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static inline int oviStrCaseEq(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return (*a == '\0' && *b == '\0');
}

static inline int oviPriorityRank(const char *priority) {
    if (strcmp(priority, "High") == 0) return 1;
    if (strcmp(priority, "Medium") == 0) return 2;
    return 3;
}

static void seedDefaultUsers(void);
static void seedDefaultShelters(void);
static void seedDefaultSOS(void);
static void seedDefaultMissing(void);
static void seedDefaultVolunteers(void);
static void seedDefaultCallCenter(void);

static void oviEnsureAllSeeded(void) {
    static int initialized = 0;
    if (initialized) return;
    initialized = 1;
    seedDefaultUsers();
    seedDefaultShelters();
    seedDefaultSOS();
    seedDefaultMissing();
    seedDefaultVolunteers();
    seedDefaultCallCenter();
}

static void seedDefaultUsers(void) {
    FILE *check = fopen("users.txt", "r");
    if (check != NULL) { fclose(check); return; }

    char p1[] = "user@123", h1[65];
    char p2[] = "vol@123",  h2[65];
    computeMD5(p1, h1);
    computeMD5(p2, h2);

    FILE *fp = fopen("users.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "Demo Citizen,01711223344,Mirpur 14 Dhaka,citizen,%s,2\n", h1);
        fprintf(fp, "Rescue Volunteer,01819556677,Zindabazar Sylhet,volunteer,%s,3\n", h2);
        fclose(fp);
    }
}

static inline void oviSaveUsers(struct User list[], int count) {
    FILE *fp = fopen("users.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%s,%s,%s,%d\n",
                list[i].fullName, list[i].phone, list[i].address,
                list[i].username, list[i].password, list[i].role);
    }
    fclose(fp);
}

// =========================================================
// PART 1: ADMIN FEATURE VISIBILITY (ENABLE / DISABLE)
// =========================================================
int isFeatureEnabled(const char key[]) {
    FILE *fp = fopen("feature_config.txt", "r");
    char k[50];
    int state;
    if (fp == NULL) return 1;

    while (fscanf(fp, " %49[^,],%d\n", k, &state) == 2) {
        if (strcmp(k, key) == 0) { fclose(fp); return state; }
    }
    fclose(fp);
    return 1;
}

void setFeatureState(const char targetKey[], int newState) {
    char keys[50][50];
    int states[50], count = 0, found = 0;

    FILE *fp = fopen("feature_config.txt", "r");
    if (fp != NULL) {
        while (count < 50 && fscanf(fp, " %49[^,],%d\n", keys[count], &states[count]) == 2) {
            if (strcmp(keys[count], targetKey) == 0) { states[count] = newState; found = 1; }
            count++;
        }
        fclose(fp);
    }

    if (!found && count < 50) {
        snprintf(keys[count], 50, "%s", targetKey);
        states[count++] = newState;
    }

    fp = fopen("feature_config.txt", "w");
    if (fp != NULL) {
        for (int i = 0; i < count; i++) fprintf(fp, "%s,%d\n", keys[i], states[i]);
        fclose(fp);
    }
}

void manageFeatureVisibility(int role) {
    if (role != 1) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Admin can manage feature visibility!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    const int TOTAL_FEATURES = 13;
    const char *featureKeys[13] = {
        "flood_module",
        "dengue_module",
        "fire_module",
        "dynamic_modules",
        "weather_monitor",
        "diseye_ai",
        "sos_feature",
        "missing_feature",
        "call_center",
        "feedback_feature",
        "donation_portal",
        "public_campaigns",
        "training_academy"
    };
    const char *featureLabels[13] = {
        "Flood Management Module",
        "Dengue Management Module",
        "Fire Management Module",
        "Dynamic Disaster Modules",
        "Weather, Rainfall & River Monitor",
        "DisEye AI Assistant",
        "Flood SOS & Rescue Queue",
        "Missing-Person Records",
        "SDRM Call Center Hotline",
        "User Feedback System",
        "Donation & Fundraising Drives Portal",
        "Public Campaigns & Events (Free/Paid)",
        "Volunteer Hybrid Training Academy"
    };

    int choice;
    do {
        clearScreen();
        printHeaderBox("ADMIN PANEL: ENABLE / DISABLE USER FEATURES",
                       "Disabled features are hidden from Citizens & Volunteers");

        for (int i = 0; i < TOTAL_FEATURES; i++) {
            int enabled = isFeatureEnabled(featureKeys[i]);
            printf(" %s[%2d]%s %-41s %s[%s]%s\n",
                   CLR_TH_PRIMARY, i + 1, CLR_RESET, featureLabels[i],
                   enabled ? CLR_BRIGHT_GREEN : CLR_BRIGHT_RED,
                   enabled ? "ENABLED - Visible" : "DISABLED - Hidden", CLR_RESET);
        }
        printf("\n %s[14]%s %sEnable ALL Features (Reset Defaults)%s\n",
               CLR_BRIGHT_GREEN, CLR_RESET, CLR_BRIGHT_WHITE, CLR_RESET);
        printf(" %s[ 0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sSelect feature to toggle (1-13, 14 = Enable All, 0 = Back):%s ",
               CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice >= 1 && choice <= TOTAL_FEATURES) {
            int idx = choice - 1;
            int nextState = isFeatureEnabled(featureKeys[idx]) ? 0 : 1;
            setFeatureState(featureKeys[idx], nextState);
            printf("\n %s[Success]: '%s' is now %s!%s\n",
                   CLR_BRIGHT_GREEN, featureLabels[idx],
                   nextState ? "ENABLED (Visible)" : "DISABLED (Hidden)", CLR_RESET);
            pauseScreen();
        } else if (choice == 14) {
            for (int i = 0; i < TOTAL_FEATURES; i++) {
                setFeatureState(featureKeys[i], 1);
            }
            printf("\n %s[Success]: All 13 features have been ENABLED (Defaults Restored)!%s\n",
                   CLR_BRIGHT_GREEN, CLR_RESET);
            pauseScreen();
        } else if (choice != 0) {
            printf("\n%s[Error]: Invalid choice!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

// =========================================================
// PART 2: USER AUTHENTICATION (MD5 HASHED) & PROFILE
// =========================================================
int isValidPassword(char pass[]) {
    int len = (int)strlen(pass);
    if (len < 6) {
        printf("\n%s[Weak Password]: Password must be at least 6 characters!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        return 0;
    }

    int hasSpecial = 0;
    for (int i = 0; i < len; i++) {
        char ch = pass[i];
        if (ch == ',') {
            printf("\n%s[Error]: Comma (,) is not allowed in password!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            return 0;
        }
        if (!isalnum((unsigned char)ch)) hasSpecial = 1;
    }

    if (!hasSpecial) {
        printf("\n%s[Weak Password]: Add at least 1 special symbol (@, #, $, !).%s\n", CLR_BRIGHT_YELLOW, CLR_RESET);
        return 0;
    }
    return 1;
}

void setNewPassword(char targetPass[]) {
    char pass[30], confirmPass[30], hashedPass[65];
    while (1) {
        printf("\n %s[Rule: Min 6 chars & at least 1 special symbol (@, #, $, !)]%s\n", CLR_DIM, CLR_RESET);
        printf(" Enter Password (no spaces): ");
        scanf("%29s", pass); oviClearBuf();
        if (!isValidPassword(pass)) continue;

        printf(" Confirm Password: ");
        scanf("%29s", confirmPass); oviClearBuf();

        if (strcmp(pass, confirmPass) != 0) {
            printf("\n%s[Error]: Passwords do not match! Try again.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        } else {
            computeMD5(pass, hashedPass);
            strcpy(targetPass, hashedPass);
            printf(" %s[Security]: Password encrypted (MD5):%s %s%.16s...%s\n",
                   CLR_BRIGHT_GREEN, CLR_RESET, CLR_DIM, hashedPass, CLR_RESET);
            break;
        }
    }
}

void registerUser(void) {
    clearScreen();
    oviEnsureAllSeeded();
    struct User newUser, temp;

    printHeaderBox("NEW USER REGISTRATION",
                   "Create a Citizen, Volunteer, or Admin Account (MD5 Secured)");

    printf(" Enter Username (no spaces/commas): ");
    scanf("%29s", newUser.username); oviClearBuf();

    if (strchr(newUser.username, ',') != NULL) {
        printf("\n%s[Error]: Comma (,) is not allowed in username!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }
    if (oviStrCaseEq(newUser.username, "admin")) {
        printf("\n%s[Error]: 'admin' is a reserved username!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    FILE *checkFp = fopen("users.txt", "r");
    if (checkFp != NULL) {
        while (fscanf(checkFp, " %49[^,],%24[^,],%99[^,],%29[^,],%64[^,],%d\n",
                      temp.fullName, temp.phone, temp.address,
                      temp.username, temp.password, &temp.role) == 6) {
            if (oviStrCaseEq(temp.username, newUser.username)) {
                printf("\n%s[Error]: Username '%s' already exists!%s\n", CLR_BRIGHT_RED, newUser.username, CLR_RESET);
                fclose(checkFp);
                pauseScreen();
                return;
            }
        }
        fclose(checkFp);
    }

    printf(" Enter Full Name: ");
    scanf(" %49[^\n]", newUser.fullName); oviClearBuf(); oviSanitize(newUser.fullName);
    printf(" Enter Phone Number: ");
    scanf(" %24[^\n]", newUser.phone); oviClearBuf(); oviSanitize(newUser.phone);
    printf(" Enter Address / District: ");
    scanf(" %99[^\n]", newUser.address); oviClearBuf(); oviSanitize(newUser.address);

    setNewPassword(newUser.password);

    printf("\n Select Role:\n");
    printf("   %s[1]%s Citizen / Victim\n", CLR_BRIGHT_GREEN, CLR_RESET);
    printf("   %s[2]%s Volunteer\n", CLR_BRIGHT_YELLOW, CLR_RESET);
    printf("   %s[3]%s Admin\n", CLR_BRIGHT_RED, CLR_RESET);
    printf(" Enter choice (1-3): ");
    int roleChoice = sdrmReadChoice();

    if (roleChoice == 3) newUser.role = 1;
    else if (roleChoice == 2) newUser.role = 3;
    else newUser.role = 2;

    FILE *fp = fopen("users.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s,%s,%s,%s,%s,%d\n",
                newUser.fullName, newUser.phone, newUser.address,
                newUser.username, newUser.password, newUser.role);
        fclose(fp);
        logAuditEvent(newUser.username, "Registered New Account");
        printf("\n%s[Success]: Account created! You can now log in as '%s'.%s\n",
               CLR_BOLD CLR_BRIGHT_GREEN, newUser.username, CLR_RESET);
    }
    pauseScreen();
}

void forgotPassword(void) {
    clearScreen();
    oviEnsureAllSeeded();
    char uname[30], phone[25];
    struct User list[100];
    int count = 0, found = 0;

    printHeaderBox("FORGOT PASSWORD RECOVERY",
                   "Verify Username & Registered Phone Number to Reset");

    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("\n%s[Error]: No registered users found!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    while (count < 100 && fscanf(fp, " %49[^,],%24[^,],%99[^,],%29[^,],%64[^,],%d\n",
                  list[count].fullName, list[count].phone, list[count].address,
                  list[count].username, list[count].password, &list[count].role) == 6) {
        count++;
    }
    fclose(fp);

    printf(" Enter Username: ");
    scanf("%29s", uname); oviClearBuf();
    printf(" Enter Registered Phone Number: ");
    scanf(" %24[^\n]", phone); oviClearBuf();

    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].username, uname) == 0 && strcmp(list[i].phone, phone) == 0) {
            printf("\n %s[Identity Verified]%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            setNewPassword(list[i].password);
            found = 1;
            break;
        }
    }

    if (found) {
        oviSaveUsers(list, count);
        logAuditEvent(uname, "Reset Password via Recovery");
        printf("\n%s[Success]: Password reset successfully!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    } else {
        printf("\n%s[Error]: Username and Phone did not match!%s\n", CLR_BRIGHT_RED, CLR_RESET);
    }
    pauseScreen();
}

int loginUser(struct User *loggedInUser) {
    oviEnsureAllSeeded();
    char uname[30], pass[30], hashedInput[65];

    while (1) {
        clearScreen();
        printHeaderBox("SDRM SYSTEM LOGIN",
                       "MD5 Encrypted Authentication  |  Role-Based Access Control");
        printf(" %sDemo Accounts:%s admin/admin@123 | use1/use@123 | vol/vol@123 | \n",
               CLR_DIM, CLR_RESET);
        printDivider(70);

        printf(" %sUsername:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        scanf("%29s", uname); oviClearBuf();
        printf(" %sPassword:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        scanf("%29s", pass); oviClearBuf();

        computeMD5(pass, hashedInput);

        if (strcmp(uname, "admin") == 0 && strcmp(pass, "admin@123") == 0) {
            strcpy(loggedInUser->fullName, "Main Admin");
            strcpy(loggedInUser->phone, "253-35-077");
            strcpy(loggedInUser->address, "SDRM Control Room");
            strcpy(loggedInUser->username, "admin");
            strcpy(loggedInUser->password, hashedInput);
            loggedInUser->role = 1;
            return 1;
        }

        FILE *fp = fopen("users.txt", "r");
        int matchFound = 0;
        if (fp != NULL) {
            struct User u;
            while (fscanf(fp, " %49[^,],%24[^,],%99[^,],%29[^,],%64[^,],%d\n",
                          u.fullName, u.phone, u.address,
                          u.username, u.password, &u.role) == 6) {
                if (strcmp(u.username, uname) == 0 &&
                   (strcmp(u.password, hashedInput) == 0 || strcmp(u.password, pass) == 0)) {
                    *loggedInUser = u;
                    matchFound = 1;
                    break;
                }
            }
            fclose(fp);
        }

        if (matchFound) return 1;

        printf("\n%s[Error]: Invalid Username or Password!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[1]%s Try Again   %s[2]%s Forgot Password   %s[0]%s Back\n",
               CLR_CYAN, CLR_RESET, CLR_YELLOW, CLR_RESET, CLR_RED, CLR_RESET);
        printf(" Enter choice: ");
        int retryChoice = sdrmReadChoice();

        if (retryChoice == 1) continue;
        else if (retryChoice == 2) forgotPassword();
        else return 0;
    }
}

void manageProfile(struct User *currentUser) {
    clearScreen();
    printHeaderBox("MY PROFILE & ACCOUNT SETTINGS", "View or Update Account Details");
    printf("  Full Name : %s%s%s\n", CLR_BOLD CLR_BRIGHT_WHITE, currentUser->fullName, CLR_RESET);
    printf("  Username  : %s%s%s\n", CLR_CYAN, currentUser->username, CLR_RESET);
    printf("  Phone     : %s\n", currentUser->phone);
    printf("  Address   : %s\n", currentUser->address);
    printf("  Role      : ");
    if (currentUser->role == 1) printf("%s[ ADMIN ]%s\n", CLR_BRIGHT_RED, CLR_RESET);
    else if (currentUser->role == 2) printf("%s[ CITIZEN / VICTIM ]%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
    else printf("%s[ VOLUNTEER ]%s\n", CLR_BRIGHT_YELLOW, CLR_RESET);
    printDivider(70);

    if (strcmp(currentUser->username, "admin") == 0) {
        printf(" %s[Info]: Built-in Master Admin profile is read-only.%s\n", CLR_DIM, CLR_RESET);
        pauseScreen();
        return;
    }

    printf(" %s[1]%s Update Phone & Address\n", CLR_TH_PRIMARY, CLR_RESET);
    printf(" %s[2]%s Change Password\n", CLR_TH_ACCENT, CLR_RESET);
    printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
    printf(" Enter choice: ");
    int choice = sdrmReadChoice();

    if (choice == 1) {
        printf(" Enter New Phone: ");
        scanf(" %24[^\n]", currentUser->phone); oviClearBuf(); oviSanitize(currentUser->phone);
        printf(" Enter New Address: ");
        scanf(" %99[^\n]", currentUser->address); oviClearBuf(); oviSanitize(currentUser->address);
    } else if (choice == 2) {
        setNewPassword(currentUser->password);
    } else {
        return;
    }

    struct User list[100];
    int count = 0;
    FILE *fp = fopen("users.txt", "r");
    if (fp != NULL) {
        while (count < 100 && fscanf(fp, " %49[^,],%24[^,],%99[^,],%29[^,],%64[^,],%d\n",
                      list[count].fullName, list[count].phone, list[count].address,
                      list[count].username, list[count].password, &list[count].role) == 6) {
            if (strcmp(list[count].username, currentUser->username) == 0) list[count] = *currentUser;
            count++;
        }
        fclose(fp);
        oviSaveUsers(list, count);
        logAuditEvent(currentUser->username, "Updated User Profile");
        printf("\n%s[Success]: Profile updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        pauseScreen();
    }
}

// =========================================================
// PART 3: CENTRAL ALERT, CALL CENTER & FEEDBACK
// =========================================================
struct CallCenterLog {
    int id;
    char callerName[50], phone[25], issue[120], status[20];
};

static void seedDefaultCallCenter(void) {
    FILE *check = fopen("call_center.txt", "r");
    if (check != NULL) { fclose(check); return; }
    FILE *fp = fopen("call_center.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Kamrul Hasan,01715443322,Need rescue boat callback near Parshuram Feni,Pending\n");
        fprintf(fp, "2,Nusrat Jahan,01822998811,Asking nearest open flood shelter in Sunamganj,In Progress\n");
        fprintf(fp, "3,Rafiqul Islam,01911776655,Emergency ORS and water purification tablets inquiry,Resolved\n");
        fclose(fp);
    }
}

void showCentralAlert(void) {
    oviEnsureAllSeeded();
    char alertMsg[150] = "";
    FILE *fp = fopen("alert.txt", "r");
    if (fp != NULL) {
        if (fgets(alertMsg, sizeof(alertMsg), fp) != NULL) {
            alertMsg[strcspn(alertMsg, "\r\n")] = '\0';
        }
        fclose(fp);
    }
    if (alertMsg[0] != '\0') {
        printf(" %s[ALERT]%s %s%s%s\n", CLR_BOLD CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_YELLOW, alertMsg, CLR_RESET);
    } else {
        printf(" %s[ALERT]%s %sMONSOON WATCH: Sylhet & Feni Rivers Above Danger Level - DisEye AI Online!%s\n",
               CLR_BOLD CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_YELLOW, CLR_RESET);
    }
}

void updateCentralAlert(void) {
    clearScreen();
    char newAlert[150];
    printHeaderBox("UPDATE CENTRAL PRE-DISASTER ALERT",
                   "Broadcast Live Warning Across Landing Page & Dashboard");
    printf(" Enter New Alert Message: ");
    if (scanf(" %149[^\n]", newAlert) == 1) {
        oviClearBuf();
        FILE *fp = fopen("alert.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "%s\n", newAlert);
            fclose(fp);
            printf("\n%s[Success]: Central alert updated live!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
        }
    }
    pauseScreen();
}

void submitCallCenterRequest(void) {
    clearScreen();
    seedDefaultCallCenter();
    struct CallCenterLog req, temp;
    int lastId = 0;

    FILE *fp = fopen("call_center.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d,%49[^,],%24[^,],%119[^,],%19[^\n]\n",
                      &temp.id, temp.callerName, temp.phone, temp.issue, temp.status) == 5) {
            if (temp.id > lastId) lastId = temp.id;
        }
        fclose(fp);
    }
    req.id = lastId + 1;

    printHeaderBox("SDRM CALL CENTER: CALLBACK / CALL REQUEST",
                   "24/7 SDRM Control Room Hotline: +253-35-077");

    printf(" Your Name: "); scanf(" %49[^\n]", req.callerName); oviClearBuf(); oviSanitize(req.callerName);
    printf(" Your Phone Number: "); scanf(" %24[^\n]", req.phone); oviClearBuf(); oviSanitize(req.phone);
    printf(" Emergency / Callback Reason: "); scanf(" %119[^\n]", req.issue); oviClearBuf(); oviSanitize(req.issue);
    strcpy(req.status, "Pending");

    fp = fopen("call_center.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d,%s,%s,%s,%s\n", req.id, req.callerName, req.phone, req.issue, req.status);
        fclose(fp);
        logAuditEvent(req.callerName, "Logged Call Center Callback Request");
        printf("\n%s[Success]: Call request logged! Ticket ID: #%d | Status: Pending%s\n",
               CLR_BRIGHT_GREEN, req.id, CLR_RESET);
    }
    pauseScreen();
}

void viewAndManageCallCenterLogs(int role) {
    seedDefaultCallCenter();
    int actionChoice;
    do {
        clearScreen();
        printHeaderBox("SDRM CALL CENTER TICKET LOGS", "Active Callback Queue & Dispatch Status");

        struct CallCenterLog list[100];
        int count = 0;
        FILE *fp = fopen("call_center.txt", "r");
        if (fp != NULL) {
            while (count < 100 && fscanf(fp, "%d,%49[^,],%24[^,],%119[^,],%19[^\n]\n",
                          &list[count].id, list[count].callerName, list[count].phone,
                          list[count].issue, list[count].status) == 5) count++;
            fclose(fp);
        }

        if (count == 0) {
            printf("\n %s[Info]: No call center requests found.%s\n", CLR_YELLOW, CLR_RESET);
            pauseScreen();
            return;
        }

        for (int i = 0; i < count; i++) {
            const char *sClr = (strcmp(list[i].status, "Pending") == 0) ? CLR_BRIGHT_RED :
                               (strcmp(list[i].status, "Resolved") == 0 ? CLR_BRIGHT_GREEN : CLR_BRIGHT_YELLOW);
            printf(" %sTicket #%d%s | Status: %s[%s]%s\n", CLR_TH_PRIMARY, list[i].id, CLR_RESET, sClr, list[i].status, CLR_RESET);
            printf("   Caller : %-24s | Phone: %s\n", list[i].callerName, list[i].phone);
            printf("   Issue  : %s\n", list[i].issue);
            printDivider(70);
        }

        if (role != 1 && role != 3) { pauseScreen(); return; }

        printf(" %s[1]%s Update Ticket Status (Pending / In Progress / Resolved)\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[0]%s Back\n Enter choice: ", CLR_DIM, CLR_RESET);
        actionChoice = sdrmReadChoice();

        if (actionChoice == 1) {
            printf(" Enter Ticket ID #: ");
            int targetId = sdrmReadChoice(), found = 0, updated = 0;

            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    printf(" Select Status (1. Pending | 2. In Progress | 3. Resolved): ");
                    int s = sdrmReadChoice();
                    if (s == 1) { strcpy(list[i].status, "Pending"); updated = 1; }
                    else if (s == 2) { strcpy(list[i].status, "In Progress"); updated = 1; }
                    else if (s == 3) { strcpy(list[i].status, "Resolved"); updated = 1; }
                    else printf("\n%s[Invalid Status Option]%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    break;
                }
            }

            if (updated) {
                fp = fopen("call_center.txt", "w");
                if (fp != NULL) {
                    for (int i = 0; i < count; i++)
                        fprintf(fp, "%d,%s,%s,%s,%s\n", list[i].id, list[i].callerName, list[i].phone, list[i].issue, list[i].status);
                    fclose(fp);
                }
                logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Call Center Ticket Status");
                printf("\n%s[Success]: Ticket #%d updated!%s\n", CLR_BRIGHT_GREEN, targetId, CLR_RESET);
            } else if (!found) {
                printf("\n%s[Error]: Ticket ID #%d not found!%s\n", CLR_BRIGHT_RED, targetId, CLR_RESET);
            }
            pauseScreen();
        }
    } while (actionChoice != 0);
}

void sdrmCallCenterMenu(int role) {
    if (role != 1 && !isFeatureEnabled("call_center")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: SDRM Call Center is currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        clearScreen();
        printHeaderBox("SDRM 24/7 EMERGENCY CALL CENTER DESK", "Control Room Hotline: +253-35-077");
        printf(" %s[1]%s Request a Callback / Log Emergency Call\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[2]%s View Call Requests & Status%s\n", CLR_TH_PRIMARY, CLR_RESET,
               (role == 1 || role == 3) ? " [Manage Enabled]" : "");
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) submitCallCenterRequest();
        else if (choice == 2) viewAndManageCallCenterLogs(role);
        else if (choice != 0) { printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); }
    } while (choice != 0);
}

void emergencyDirectory(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("NATIONAL & SDRM EMERGENCY HELPLINE DIRECTORY",
                       "24/7 Toll-Free Bangladesh Emergency Services");

        printf(" %s[1]%s National Emergency (Police/Fire/Ambulance) : %s999%s\n", CLR_BRIGHT_RED, CLR_RESET, CLR_BOLD CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[2]%s Fire Service & Civil Defence Hotline       : %s16163%s\n", CLR_BRIGHT_YELLOW, CLR_RESET, CLR_BOLD CLR_BRIGHT_YELLOW, CLR_RESET);
        printf(" %s[3]%s Directorate General of Health (Dengue/Med) : %s16263%s\n", CLR_BRIGHT_GREEN, CLR_RESET, CLR_BOLD CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[4]%s Weather & Cyclone IVR Forecast (BMD)       : %s1090%s\n", CLR_BRIGHT_CYAN, CLR_RESET, CLR_BOLD CLR_BRIGHT_CYAN, CLR_RESET);
        printf(" %s[5]%s Govt Information & Disaster Relief         : %s333%s\n", CLR_BRIGHT_CYAN, CLR_RESET, CLR_BOLD CLR_BRIGHT_CYAN, CLR_RESET);

        if (role == 1 || isFeatureEnabled("call_center")) {
            printDivider(70);
            printf(" %s[6]%s %sOpen SDRM Control Room Call Center Desk%s (%s+253-35-077%s)\n",
                   CLR_BRIGHT_MAGENTA, CLR_RESET, CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET, CLR_BRIGHT_YELLOW, CLR_RESET);
        }
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 6 && (role == 1 || isFeatureEnabled("call_center"))) sdrmCallCenterMenu(role);
        else if (choice >= 1 && choice <= 5) {
            printf("\n %s[Info]: Dial the displayed toll-free emergency number directly from your phone.%s\n", CLR_BRIGHT_CYAN, CLR_RESET);
            pauseScreen();
        } else if (choice != 0) {
            printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}


// =========================================================
// PART 4: DYNAMIC DISASTER MODULES ENGINE
// =========================================================
#include "dynamic_mod.h"

// =========================================================
// PART 5: FLOOD PRE-DISASTER - SHELTERS & VOLUNTEERS
// =========================================================
struct FloodShelter {
    int id, maxCapacity, currentOccupancy;
    char name[60], location[80], contact[25], status[20];
};

static void seedDefaultShelters(void) {
    FILE *check = fopen("flood_shelters.txt", "r");
    if (check != NULL) { fclose(check); return; }
    FILE *fp = fopen("flood_shelters.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Sylhet Govt High School Shelter,Mirabazar Sylhet,01711000111,500,180,Available\n");
        fprintf(fp, "2,Sunamganj Sadar Cyclone Shelter,Sadar Hospital Road Sunamganj,01822000222,350,310,Limited\n");
        fprintf(fp, "3,Feni Central Flood Relief Center,Station Road Feni,01933000333,400,400,Full\n");
        fprintf(fp, "4,Kurigram Collectorate Shelter,Chilmari Road Kurigram,01744000444,450,165,Available\n");
        fprintf(fp, "5,Cumilla Victoria College Relief Camp,Kandirpar Cumilla,01655000555,600,470,Limited\n");
        fprintf(fp, "6,Khulna Polder-32 Emergency Center,Dacope Upazila Khulna,01866000666,300,95,Available\n");
        fclose(fp);
    }
}

static inline void oviSaveShelters(struct FloodShelter list[], int count) {
    FILE *fp = fopen("flood_shelters.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%s,%d,%d,%s\n", list[i].id, list[i].name, list[i].location,
                list[i].contact, list[i].maxCapacity, list[i].currentOccupancy, list[i].status);
    fclose(fp);
}

static inline void oviAutoShelterStatus(struct FloodShelter *s) {
    int pct = (s->maxCapacity > 0) ? (s->currentOccupancy * 100) / s->maxCapacity : 0;
    strcpy(s->status, (pct >= 95) ? "Full" : (pct >= 70 ? "Limited" : "Available"));
}

void viewShelters(void) {
    clearScreen();
    seedDefaultShelters();
    printHeaderBox("FLOOD SHELTER DIRECTORY & LIVE OCCUPANCY",
                   "Color Legend: [Available] Green | [Limited] Yellow | [Full] Red");

    FILE *fp = fopen("flood_shelters.txt", "r");
    struct FloodShelter s;
    int count = 0;

    if (fp != NULL) {
        while (fscanf(fp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                      &s.id, s.name, s.location, s.contact,
                      &s.maxCapacity, &s.currentOccupancy, s.status) == 7) {
            count++;
            int pct = (s.maxCapacity > 0) ? (s.currentOccupancy * 100) / s.maxCapacity : 0;
            const char *sClr = (strcmp(s.status, "Full") == 0 || pct >= 95) ? CLR_BRIGHT_RED :
                               ((strcmp(s.status, "Limited") == 0 || pct >= 70) ? CLR_BRIGHT_YELLOW : CLR_BRIGHT_GREEN);

            printf(" %s#%d%s %s%-36s%s | Status: %s[%s]%s\n",
                   CLR_TH_PRIMARY, s.id, CLR_RESET, CLR_BOLD CLR_BRIGHT_WHITE, s.name, CLR_RESET, sClr, s.status, CLR_RESET);
            printf("    Location  : %-33s | Phone: %s\n", s.location, s.contact);
            printf("    Occupancy : %3d / %-3d Persons  ", s.currentOccupancy, s.maxCapacity);
            printProgressBar(pct, 20, 1);
            printf("\n");
            printDivider(70);
        }
        fclose(fp);
    }

    if (count == 0) printf("\n %s[Info]: No shelter records found.%s\n", CLR_YELLOW, CLR_RESET);
    pauseScreen();
}

void manageShelters(int role) {
    if (role != 1 && role != 3) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Admin and Volunteers can manage shelters!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    seedDefaultShelters();
    int choice;
    do {
        clearScreen();
        printHeaderBox("SHELTER CAPACITY & RECORDS MANAGEMENT", "Update Live Occupancy or Register New Shelters");
        printf(" %s[1]%s View Current Shelter Capacity Records\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[2]%s Update Shelter Occupancy & Status\n", CLR_TH_ACCENT, CLR_RESET);
        if (role == 1) printf(" %s[3]%s [Admin] Add New Shelter Record\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) {
            viewShelters();
        } else if (choice == 2) {
            struct FloodShelter list[50];
            int count = 0, found = 0;
            FILE *fp = fopen("flood_shelters.txt", "r");
            if (fp != NULL) {
                while (count < 50 && fscanf(fp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                              &list[count].id, list[count].name, list[count].location, list[count].contact,
                              &list[count].maxCapacity, &list[count].currentOccupancy, list[count].status) == 7) count++;
                fclose(fp);
            }

            printf("\n Enter Shelter ID to Update: ");
            int targetId = sdrmReadChoice();
            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    printf(" Updating: %s%s%s (Max: %d)\n Enter New Occupancy Count: ",
                           CLR_BOLD, list[i].name, CLR_RESET, list[i].maxCapacity);
                    list[i].currentOccupancy = sdrmReadChoice();
                    if (list[i].currentOccupancy < 0) list[i].currentOccupancy = 0;
                    oviAutoShelterStatus(&list[i]);

                    printf(" Status (0. Auto [%s] | 1. Available | 2. Limited | 3. Full): ", list[i].status);
                    int sChoice = sdrmReadChoice();
                    if (sChoice == 1) strcpy(list[i].status, "Available");
                    else if (sChoice == 2) strcpy(list[i].status, "Limited");
                    else if (sChoice == 3) strcpy(list[i].status, "Full");
                    break;
                }
            }

            if (found) {
                oviSaveShelters(list, count);
                logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Flood Shelter Capacity");
                printf("\n%s[Success]: Shelter #%d capacity updated!%s\n", CLR_BRIGHT_GREEN, targetId, CLR_RESET);
            } else {
                printf("\n%s[Error]: Shelter ID not found!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            }
            pauseScreen();
        } else if (choice == 3 && role == 1) {
            struct FloodShelter ns, temp;
            int lastId = 0;
            FILE *fp = fopen("flood_shelters.txt", "r");
            if (fp != NULL) {
                while (fscanf(fp, "%d,%59[^,],%79[^,],%24[^,],%d,%d,%19[^\n]\n",
                              &temp.id, temp.name, temp.location, temp.contact,
                              &temp.maxCapacity, &temp.currentOccupancy, temp.status) == 7)
                    if (temp.id > lastId) lastId = temp.id;
                fclose(fp);
            }
            ns.id = lastId + 1;

            printf("\n %s%sADD NEW SHELTER RECORD%s\n", CLR_BOLD, CLR_TH_PRIMARY, CLR_RESET);
            printf(" Shelter Name: "); scanf(" %59[^\n]", ns.name); oviClearBuf(); oviSanitize(ns.name);
            printf(" Location / District: "); scanf(" %79[^\n]", ns.location); oviClearBuf(); oviSanitize(ns.location);
            printf(" Contact Number: "); scanf(" %24[^\n]", ns.contact); oviClearBuf(); oviSanitize(ns.contact);
            printf(" Max Capacity: "); ns.maxCapacity = sdrmReadChoice();
            if (ns.maxCapacity <= 0) ns.maxCapacity = 100;
            printf(" Current Occupancy: "); ns.currentOccupancy = sdrmReadChoice();
            if (ns.currentOccupancy < 0) ns.currentOccupancy = 0;
            oviAutoShelterStatus(&ns);

            fp = fopen("flood_shelters.txt", "a");
            if (fp != NULL) {
                fprintf(fp, "%d,%s,%s,%s,%d,%d,%s\n", ns.id, ns.name, ns.location,
                        ns.contact, ns.maxCapacity, ns.currentOccupancy, ns.status);
                fclose(fp);
                logAuditEvent("Admin", "Added New Flood Shelter");
                printf("\n%s[Success]: Shelter '%s' added! (ID: #%d)%s\n", CLR_BRIGHT_GREEN, ns.name, ns.id, CLR_RESET);
            }
            pauseScreen();
        }
    } while (choice != 0);
}

struct VolunteerApp {
    int id;
    char fullName[50], phone[25], skills[80], availability[40], assignedTask[80], taskStatus[30];
};

static void seedDefaultVolunteers(void) {
    FILE *check = fopen("volunteer_apps.txt", "r");
    if (check != NULL) { fclose(check); return; }
    FILE *fp = fopen("volunteer_apps.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Tanvir Ahmed,01712340001,Swimming & Speedboat Ops,24/7 On-Call,Rescue Operation Dispatch,In Progress\n");
        fprintf(fp, "2,Farhana Akter,01812340002,First Aid & Nursing,Full-Time,Shelter Management Support,In Progress\n");
        fprintf(fp, "3,Mehedi Hasan,01912340003,Logistics & Relief Driving,Weekends,Food & Water Distribution,Completed\n");
        fprintf(fp, "4,Sadia Afrin,01612340004,Radio Comms & Coordination,Full-Time,Unassigned,Pending Review\n");
        fclose(fp);
    }
}

static inline void oviSaveVolunteers(struct VolunteerApp list[], int count) {
    FILE *fp = fopen("volunteer_apps.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%s\n", list[i].id, list[i].fullName, list[i].phone,
                list[i].skills, list[i].availability, list[i].assignedTask, list[i].taskStatus);
    fclose(fp);
}

void submitVolunteerApplication(void) {
    clearScreen();
    seedDefaultVolunteers();
    struct VolunteerApp app, temp;
    int lastId = 0;

    FILE *fp = fopen("volunteer_apps.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d,%49[^,],%24[^,],%79[^,],%39[^,],%79[^,],%29[^\n]\n",
                      &temp.id, temp.fullName, temp.phone, temp.skills,
                      temp.availability, temp.assignedTask, temp.taskStatus) == 7)
            if (temp.id > lastId) lastId = temp.id;
        fclose(fp);
    }
    app.id = lastId + 1;

    printHeaderBox("VOLUNTEER RECRUITMENT APPLICATION", "Join SDRM Field Rescue & Relief Operations");
    printf(" Full Name: "); scanf(" %49[^\n]", app.fullName); oviClearBuf(); oviSanitize(app.fullName);
    printf(" Phone Number: "); scanf(" %24[^\n]", app.phone); oviClearBuf(); oviSanitize(app.phone);
    printf(" Skills (e.g., First Aid / Swimming / Boat): "); scanf(" %79[^\n]", app.skills); oviClearBuf(); oviSanitize(app.skills);
    printf(" Availability (e.g., Weekends / Full-Time): "); scanf(" %39[^\n]", app.availability); oviClearBuf(); oviSanitize(app.availability);
    strcpy(app.assignedTask, "Unassigned");
    strcpy(app.taskStatus, "Pending Review");

    fp = fopen("volunteer_apps.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%s\n", app.id, app.fullName, app.phone,
                app.skills, app.availability, app.assignedTask, app.taskStatus);
        fclose(fp);
        logAuditEvent(app.fullName, "Submitted Volunteer Recruitment Application");
        printf("\n%s[Success]: Application registered! Applicant ID: #%d%s\n", CLR_BRIGHT_GREEN, app.id, CLR_RESET);
    }
    pauseScreen();
}

void viewAndManageVolunteerTasks(int role) {
    seedDefaultVolunteers();
    int choice;
    do {
        clearScreen();
        printHeaderBox("VOLUNTEER ROSTER & FIELD MISSIONS", "Active Rescue Teams & Task Assignments");

        struct VolunteerApp list[100];
        int count = 0;
        FILE *fp = fopen("volunteer_apps.txt", "r");
        if (fp != NULL) {
            while (count < 100 && fscanf(fp, "%d,%49[^,],%24[^,],%79[^,],%39[^,],%79[^,],%29[^\n]\n",
                          &list[count].id, list[count].fullName, list[count].phone, list[count].skills,
                          list[count].availability, list[count].assignedTask, list[count].taskStatus) == 7) count++;
            fclose(fp);
        }

        if (count == 0) { printf("\n %s[Info]: No volunteer applications found.%s\n", CLR_YELLOW, CLR_RESET); pauseScreen(); return; }

        for (int i = 0; i < count; i++) {
            const char *sClr = (strcmp(list[i].taskStatus, "Completed") == 0) ? CLR_BRIGHT_GREEN :
                               (strstr(list[i].taskStatus, "Pending") ? CLR_BRIGHT_RED : CLR_BRIGHT_YELLOW);
            printf(" %sVolunteer #%d%s: %s%-22s%s | Phone: %s\n",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET, CLR_BOLD CLR_BRIGHT_WHITE, list[i].fullName, CLR_RESET, list[i].phone);
            printf("    Skills : %-28s | Avail: %s\n", list[i].skills, list[i].availability);
            printf("    Mission: %-28s | Status: %s[%s]%s\n", list[i].assignedTask, sClr, list[i].taskStatus, CLR_RESET);
            printDivider(70);
        }

        if (role == 1) {
            printf(" %s[1]%s Assign Mission Task\n %s[2]%s Update Volunteer Task Status\n %s[0]%s Back\n",
                   CLR_BRIGHT_GREEN, CLR_RESET, CLR_BRIGHT_YELLOW, CLR_RESET, CLR_DIM, CLR_RESET);
        } else if (role == 3) {
            printf(" %s[1]%s Update My Mission Status\n %s[0]%s Back\n", CLR_BRIGHT_YELLOW, CLR_RESET, CLR_DIM, CLR_RESET);
        } else {
            pauseScreen();
            return;
        }

        printf(" Enter choice: ");
        choice = sdrmReadChoice();

        if (role == 1 && choice == 1) {
            printf(" Enter Volunteer ID #: ");
            int targetId = sdrmReadChoice(), found = 0;
            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    printf("\n Mission for %s:\n  1. Rescue Operation Dispatch\n  2. Food & Water Distribution\n"
                           "  3. Shelter Management Support\n  4. Casualty & Missing Reporting\n  5. Public Safety Awareness\n Choice (1-5): ",
                           list[i].fullName);
                    int t = sdrmReadChoice();
                    const char *tasks[5] = {
                        "Rescue Operation Dispatch", "Food & Water Distribution",
                        "Shelter Management Support", "Casualty & Missing Reporting", "Public Safety Awareness"
                    };
                    strcpy(list[i].assignedTask, (t >= 1 && t <= 5) ? tasks[t - 1] : "General Disaster Relief");
                    strcpy(list[i].taskStatus, "In Progress");
                    break;
                }
            }
            if (found) {
                oviSaveVolunteers(list, count);
                logAuditEvent("Admin", "Assigned Volunteer Mission Task");
                printf("\n%s[Success]: Mission assigned!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            } else printf("\n%s[Error]: Volunteer ID not found!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        } else if ((role == 1 && choice == 2) || (role == 3 && choice == 1)) {
            printf(" Enter Volunteer ID #: ");
            int targetId = sdrmReadChoice(), found = 0, updated = 0;
            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    printf(" Status (1. In Progress | 2. Completed | 3. Pending): ");
                    int s = sdrmReadChoice();
                    if (s == 1) { strcpy(list[i].taskStatus, "In Progress"); updated = 1; }
                    else if (s == 2) { strcpy(list[i].taskStatus, "Completed"); updated = 1; }
                    else if (s == 3) { strcpy(list[i].taskStatus, "Pending"); updated = 1; }
                    else printf("\n%s[Invalid Status Option]%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    break;
                }
            }
            if (updated) {
                oviSaveVolunteers(list, count);
                logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Volunteer Task Status");
                printf("\n%s[Success]: Task status updated!%s\n", CLR_BRIGHT_GREEN, CLR_RESET);
            } else if (!found) printf("\n%s[Error]: Volunteer ID not found!%s\n", CLR_BRIGHT_RED, CLR_RESET);
            pauseScreen();
        }
    } while (choice != 0);
}

void floodPreDisasterMenu(int role) {
    int choice;
    do {
        clearScreen();
        printHeaderBox("FLOOD PRE-DISASTER: SHELTERS & VOLUNTEERS",
                       "Preparedness, Occupancy Monitoring & Team Readiness");
        printf(" %s[1]%s View Safe Shelter Locations & Occupancy Bars\n", CLR_TH_PRIMARY, CLR_RESET);
        if (role == 1 || role == 3) {
            printf(" %s[2]%s Manage Shelter Capacity Records\n", CLR_TH_ACCENT, CLR_RESET);
            printf(" %s[3]%s View & Manage Volunteer Roster / Missions\n", CLR_BRIGHT_GREEN, CLR_RESET);
        } else {
            printf(" %s[2]%s Submit Volunteer Recruitment Application\n", CLR_BRIGHT_GREEN, CLR_RESET);
        }
        printf(" %s[0]%s Back to Flood Module\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) viewShelters();
        else if (choice == 2) {
            if (role == 1 || role == 3) manageShelters(role);
            else submitVolunteerApplication();
        } else if (choice == 3 && (role == 1 || role == 3)) viewAndManageVolunteerTasks(role);
        else if (choice != 0) { printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); }
    } while (choice != 0);
}

// =========================================================
// PART 6: FLOOD DURING-DISASTER - PRIORITY-SORTED SOS QUEUE
// =========================================================
struct FloodSOS {
    int id, affectedPeople;
    char name[50], location[60], emergencyType[40], details[120], priority[15], assignedVolunteer[50], status[25];
};

static void seedDefaultSOS(void) {
    FILE *check = fopen("flood_sos.txt", "r");
    if (check != NULL) { fclose(check); return; }
    FILE *fp = fopen("flood_sos.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Abdul Karim,Parshuram Feni,Rescue / Boat Needed,14,Water reached roof level with 3 children trapped,High,Tanvir Speedboat Unit,In Progress\n");
        fprintf(fp, "2,Shirin Akter,Tahirpur Sunamganj,Medical Emergency,5,Pregnant patient needs urgent boat evacuation,High,Unassigned,Pending\n");
        fprintf(fp, "3,Mahmudul Haque,Companiganj Sylhet,Food & Water,22,Cut off for 36 hours no clean drinking water,Medium,Mehedi Relief Team,Assigned\n");
        fprintf(fp, "4,Rashed Mia,Chilmari Kurigram,Rescue / Boat Needed,8,Riverbank erosion near house need transport,Medium,Unassigned,Pending\n");
        fprintf(fp, "5,Anisur Rahman,Burichang Cumilla,Food & Water,6,Safely evacuated to school needs dry food packs,Low,Cumilla Youth Unit,Resolved\n");
        fclose(fp);
    }
}

static inline void oviSaveSOS(struct FloodSOS list[], int count) {
    FILE *fp = fopen("flood_sos.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%s,%d,%s,%s,%s,%s\n", list[i].id, list[i].name, list[i].location,
                list[i].emergencyType, list[i].affectedPeople, list[i].details,
                list[i].priority, list[i].assignedVolunteer, list[i].status);
    fclose(fp);
}

void submitFloodSOS(void) {
    clearScreen();
    seedDefaultSOS();
    struct FloodSOS sos, temp;
    int lastId = 0;

    FILE *fp = fopen("flood_sos.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d,%49[^,],%59[^,],%39[^,],%d,%119[^,],%14[^,],%49[^,],%24[^\n]\n",
                      &temp.id, temp.name, temp.location, temp.emergencyType, &temp.affectedPeople,
                      temp.details, temp.priority, temp.assignedVolunteer, temp.status) == 9)
            if (temp.id > lastId) lastId = temp.id;
        fclose(fp);
    }
    sos.id = lastId + 1;

    printHeaderBox("SUBMIT FLOOD SOS & EMERGENCY RESCUE REQUEST",
                   "Auto-Prioritized into SDRM Rescue Dispatch Queue");

    printf(" Victim / Reporter Name: "); scanf(" %49[^\n]", sos.name); oviClearBuf(); oviSanitize(sos.name);
    printf(" Exact Location & District: "); scanf(" %59[^\n]", sos.location); oviClearBuf(); oviSanitize(sos.location);

    printf("\n Emergency Type: [1] Boat/Rescue | [2] Medical | [3] Food & Water | [4] Other\n Choice (1-4): ");
    int eChoice = sdrmReadChoice();
    if (eChoice == 1) strcpy(sos.emergencyType, "Rescue / Boat Needed");
    else if (eChoice == 2) strcpy(sos.emergencyType, "Medical Emergency");
    else if (eChoice == 3) strcpy(sos.emergencyType, "Food & Water");
    else strcpy(sos.emergencyType, "General Flood Emergency");

    printf(" Number of Affected People: ");
    sos.affectedPeople = sdrmReadChoice();
    if (sos.affectedPeople <= 0) sos.affectedPeople = 1;

    printf(" Situation Details: "); scanf(" %119[^\n]", sos.details); oviClearBuf(); oviSanitize(sos.details);

    printf("\n Priority: %s[1] High%s | %s[2] Medium%s | %s[3] Low%s\n Choice (1-3): ",
           CLR_BRIGHT_RED, CLR_RESET, CLR_BRIGHT_YELLOW, CLR_RESET, CLR_BRIGHT_GREEN, CLR_RESET);
    int pChoice = sdrmReadChoice();
    strcpy(sos.priority, (pChoice == 1) ? "High" : (pChoice == 2 ? "Medium" : "Low"));
    strcpy(sos.assignedVolunteer, "Unassigned");
    strcpy(sos.status, "Pending");

    fp = fopen("flood_sos.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d,%s,%s,%s,%d,%s,%s,%s,%s\n", sos.id, sos.name, sos.location,
                sos.emergencyType, sos.affectedPeople, sos.details, sos.priority,
                sos.assignedVolunteer, sos.status);
        fclose(fp);
        logAuditEvent(sos.name, "Submitted Flood SOS Request");
        printf("\n%s[Success]: SOS Dispatched to Priority Queue! Case ID: #%d%s\n",
               CLR_BOLD CLR_BRIGHT_GREEN, sos.id, CLR_RESET);
    }
    pauseScreen();
}

void viewAndManageFloodSOS(int role) {
    seedDefaultSOS();
    int actionChoice;
    do {
        clearScreen();
        printHeaderBox("FLOOD SOS PRIORITY QUEUE (AUTO-SORTED)",
                       "Order: Active HIGH -> MEDIUM -> LOW  |  Resolved at Bottom");

        struct FloodSOS list[100];
        int count = 0;
        FILE *fp = fopen("flood_sos.txt", "r");
        if (fp != NULL) {
            while (count < 100 && fscanf(fp, "%d,%49[^,],%59[^,],%39[^,],%d,%119[^,],%14[^,],%49[^,],%24[^\n]\n",
                          &list[count].id, list[count].name, list[count].location, list[count].emergencyType,
                          &list[count].affectedPeople, list[count].details, list[count].priority,
                          list[count].assignedVolunteer, list[count].status) == 9) count++;
            fclose(fp);
        }

        if (count == 0) { printf("\n %s[Info]: No SOS requests recorded yet.%s\n", CLR_YELLOW, CLR_RESET); pauseScreen(); return; }

        for (int i = 0; i < count - 1; i++)
            for (int j = 0; j < count - i - 1; j++) {
                int r1 = (strcmp(list[j].status, "Resolved") == 0 ? 10 : 0) + oviPriorityRank(list[j].priority);
                int r2 = (strcmp(list[j + 1].status, "Resolved") == 0 ? 10 : 0) + oviPriorityRank(list[j + 1].priority);
                if (r1 > r2) { struct FloodSOS tmp = list[j]; list[j] = list[j + 1]; list[j + 1] = tmp; }
            }

        for (int i = 0; i < count; i++) {
            const char *pClr = (strcmp(list[i].priority, "High") == 0) ? CLR_BOLD CLR_BRIGHT_RED :
                               (strcmp(list[i].priority, "Medium") == 0 ? CLR_BRIGHT_YELLOW : CLR_BRIGHT_GREEN);
            const char *sClr = (strcmp(list[i].status, "Pending") == 0) ? CLR_BRIGHT_RED :
                               (strcmp(list[i].status, "Resolved") == 0 ? CLR_BRIGHT_GREEN : CLR_BRIGHT_YELLOW);

            printf(" %sCase #%d%s | Priority: %s[%-6s]%s | Status: %s[%s]%s\n",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET, pClr, list[i].priority, CLR_RESET, sClr, list[i].status, CLR_RESET);
            printf("   Victim   : %s%s%s (%d People) | Location: %s\n",
                   CLR_BRIGHT_WHITE, list[i].name, CLR_RESET, list[i].affectedPeople, list[i].location);
            printf("   Type     : %s | Assigned: %s%s%s\n", list[i].emergencyType, CLR_TH_ACCENT, list[i].assignedVolunteer, CLR_RESET);
            printf("   Details  : %s\n", list[i].details);
            printDivider(70);
        }

        if (role != 1 && role != 3) { pauseScreen(); return; }

        printf(" %s[1]%s Assign Rescue Volunteer / Team\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[2]%s Update Case Status (Pending / In Progress / Resolved)\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[0]%s Back\n Enter choice: ", CLR_DIM, CLR_RESET);
        actionChoice = sdrmReadChoice();

        if (actionChoice == 1 || actionChoice == 2) {
            printf(" Enter Case ID #: ");
            int targetId = sdrmReadChoice(), found = 0, updated = 0;

            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    if (actionChoice == 1) {
                        printf(" Enter Volunteer / Rescue Unit Name: ");
                        scanf(" %49[^\n]", list[i].assignedVolunteer); oviClearBuf(); oviSanitize(list[i].assignedVolunteer);
                        if (strcmp(list[i].status, "Pending") == 0) strcpy(list[i].status, "Assigned");
                        updated = 1;
                    } else {
                        printf(" Select Status (1. Pending | 2. In Progress | 3. Resolved): ");
                        int s = sdrmReadChoice();
                        if (s == 1) { strcpy(list[i].status, "Pending"); updated = 1; }
                        else if (s == 2) { strcpy(list[i].status, "In Progress"); updated = 1; }
                        else if (s == 3) { strcpy(list[i].status, "Resolved"); updated = 1; }
                        else printf("\n%s[Invalid Status Option]%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    }
                    break;
                }
            }

            if (updated) {
                oviSaveSOS(list, count);
                logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Flood SOS Case");
                printf("\n%s[Success]: Case #%d updated!%s\n", CLR_BRIGHT_GREEN, targetId, CLR_RESET);
            } else if (!found) {
                printf("\n%s[Error]: Case ID #%d not found!%s\n", CLR_BRIGHT_RED, targetId, CLR_RESET);
            }
            pauseScreen();
        }
    } while (actionChoice != 0);
}

void floodSOSMenu(int role) {
    if (role != 1 && !isFeatureEnabled("sos_feature")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: Flood SOS & Rescue is currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        clearScreen();
        printHeaderBox("DURING-DISASTER: SOS & RESCUE PRIORITY QUEUE",
                       "Rapid Emergency Dispatch & Victim Evacuation Tracking");
        printf(" %s[1]%s Submit Flood SOS Request (Citizen / Victim)\n", CLR_BRIGHT_RED, CLR_RESET);
        printf(" %s[2]%s View Auto-Sorted SOS Priority Queue%s\n", CLR_TH_ACCENT, CLR_RESET,
               (role == 1 || role == 3) ? " [Dispatch Enabled]" : "");
        printf(" %s[0]%s Back to Flood Module\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) submitFloodSOS();
        else if (choice == 2) viewAndManageFloodSOS(role);
        else if (choice != 0) { printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); }
    } while (choice != 0);
}

// =========================================================
// PART 7: FLOOD POST-DISASTER - MISSING PERSONS
// =========================================================
struct MissingPerson {
    int id, age;
    char name[50], gender[15], lastLocation[60], details[100], reporterInfo[60], volunteerNote[100], status[20];
};

static void seedDefaultMissing(void) {
    FILE *check = fopen("flood_missing.txt", "r");
    if (check != NULL) { fclose(check); return; }
    FILE *fp = fopen("flood_missing.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "1,Rakibul Islam,12,Male,Feni Station Road,Blue t-shirt black shorts height 4ft 8in,Father Jalal 01711889900,Spotted near Feni College relief boat,Pending\n");
        fprintf(fp, "2,Jorina Begum,64,Female,Tahirpur Bazar Sunamganj,Green saree carries walking stick,Son Kabir 01819223344,Located safe at Sunamganj Sadar Shelter,Found\n");
        fprintf(fp, "3,Sajid Mia,19,Male,Companiganj Sylhet,Red jersey grey trousers,Brother Nabil 01922334455,Search team checking upstream shelters,Pending\n");
        fclose(fp);
    }
}

static inline void oviSaveMissing(struct MissingPerson list[], int count) {
    FILE *fp = fopen("flood_missing.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%d,%s,%s,%s,%s,%s,%s\n", list[i].id, list[i].name, list[i].age,
                list[i].gender, list[i].lastLocation, list[i].details, list[i].reporterInfo,
                list[i].volunteerNote, list[i].status);
    fclose(fp);
}

void submitMissingReport(void) {
    clearScreen();
    seedDefaultMissing();
    struct MissingPerson mp, temp;
    int lastId = 0;

    FILE *fp = fopen("flood_missing.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d,%49[^,],%d,%14[^,],%59[^,],%99[^,],%59[^,],%99[^,],%19[^\n]\n",
                      &temp.id, temp.name, &temp.age, temp.gender, temp.lastLocation,
                      temp.details, temp.reporterInfo, temp.volunteerNote, temp.status) == 9)
            if (temp.id > lastId) lastId = temp.id;
        fclose(fp);
    }
    mp.id = lastId + 1;

    printHeaderBox("SUBMIT MISSING-PERSON REPORT", "Post-Disaster Family Reunification Registry");
    printf(" Missing Person's Name: "); scanf(" %49[^\n]", mp.name); oviClearBuf(); oviSanitize(mp.name);
    printf(" Age: "); mp.age = sdrmReadChoice(); if (mp.age < 0) mp.age = 0;
    printf(" Gender (1. Male | 2. Female | 3. Other): ");
    int g = sdrmReadChoice();
    strcpy(mp.gender, (g == 1) ? "Male" : (g == 2 ? "Female" : "Other"));

    printf(" Last Known Location: "); scanf(" %59[^\n]", mp.lastLocation); oviClearBuf(); oviSanitize(mp.lastLocation);
    printf(" Identifying Details (Dress/Marks): "); scanf(" %99[^\n]", mp.details); oviClearBuf(); oviSanitize(mp.details);
    printf(" Reporter Name & Phone: "); scanf(" %59[^\n]", mp.reporterInfo); oviClearBuf(); oviSanitize(mp.reporterInfo);
    strcpy(mp.volunteerNote, "No field sightings yet");
    strcpy(mp.status, "Pending");

    fp = fopen("flood_missing.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d,%s,%d,%s,%s,%s,%s,%s,%s\n", mp.id, mp.name, mp.age, mp.gender,
                mp.lastLocation, mp.details, mp.reporterInfo, mp.volunteerNote, mp.status);
        fclose(fp);
        logAuditEvent("Reporter", "Filed Missing-Person Report");
        printf("\n%s[Success]: Missing-Person Report Recorded! Record ID: #%d%s\n", CLR_BRIGHT_GREEN, mp.id, CLR_RESET);
    }
    pauseScreen();
}

void viewAndManageMissingRecords(int role) {
    if (role != 1 && role != 3) {
        clearScreen();
        printf("\n%s[Access Denied]: Only Volunteers and Admins can access missing-person records!%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    seedDefaultMissing();
    int actionChoice;
    do {
        clearScreen();
        printHeaderBox("MISSING-PERSON RECORDS & FIELD SIGHTINGS",
                       "Confidential Search & Family Reunification Console");

        struct MissingPerson list[100];
        int count = 0;
        FILE *fp = fopen("flood_missing.txt", "r");
        if (fp != NULL) {
            while (count < 100 && fscanf(fp, "%d,%49[^,],%d,%14[^,],%59[^,],%99[^,],%59[^,],%99[^,],%19[^\n]\n",
                          &list[count].id, list[count].name, &list[count].age, list[count].gender,
                          list[count].lastLocation, list[count].details, list[count].reporterInfo,
                          list[count].volunteerNote, list[count].status) == 9) count++;
            fclose(fp);
        }

        if (count == 0) { printf("\n %s[Info]: No missing-person records found.%s\n", CLR_YELLOW, CLR_RESET); pauseScreen(); return; }

        for (int i = 0; i < count; i++) {
            const char *sClr = (strcmp(list[i].status, "Pending") == 0) ? CLR_BRIGHT_RED :
                               ((strcmp(list[i].status, "Found") == 0 || strcmp(list[i].status, "Verified") == 0) ? CLR_BRIGHT_GREEN : CLR_BRIGHT_YELLOW);
            printf(" %sRecord #%d%s | %s%-18s%s | Age: %d | %-6s | Status: %s[%s]%s\n",
                   CLR_TH_PRIMARY, list[i].id, CLR_RESET, CLR_BOLD CLR_BRIGHT_WHITE, list[i].name, CLR_RESET,
                   list[i].age, list[i].gender, sClr, list[i].status, CLR_RESET);
            printf("   Last Seen  : %s\n   ID Details : %s\n   Reporter   : %s\n   Field Note : %s%s%s\n",
                   list[i].lastLocation, list[i].details, list[i].reporterInfo, CLR_TH_ACCENT, list[i].volunteerNote, CLR_RESET);
            printDivider(70);
        }

        printf(" %s[1]%s [Volunteer/Admin] Add Field Sighting / Clue\n", CLR_TH_PRIMARY, CLR_RESET);
        if (role == 1) printf(" %s[2]%s [Admin] Update Status (Pending / Found / Verified / Closed)\n", CLR_BRIGHT_GREEN, CLR_RESET);
        printf(" %s[0]%s Back\n Enter choice: ", CLR_DIM, CLR_RESET);
        actionChoice = sdrmReadChoice();

        if (actionChoice == 1 || (role == 1 && actionChoice == 2)) {
            printf(" Enter Record ID #: ");
            int targetId = sdrmReadChoice(), found = 0, updated = 0;

            for (int i = 0; i < count; i++) {
                if (list[i].id == targetId) {
                    found = 1;
                    if (actionChoice == 1) {
                        printf(" Enter Field Sighting / Update Note: ");
                        scanf(" %99[^\n]", list[i].volunteerNote); oviClearBuf(); oviSanitize(list[i].volunteerNote);
                        updated = 1;
                    } else {
                        printf(" Status (1. Pending | 2. Found | 3. Verified | 4. Closed): ");
                        int s = sdrmReadChoice();
                        if (s == 1) { strcpy(list[i].status, "Pending"); updated = 1; }
                        else if (s == 2) { strcpy(list[i].status, "Found"); updated = 1; }
                        else if (s == 3) { strcpy(list[i].status, "Verified"); updated = 1; }
                        else if (s == 4) { strcpy(list[i].status, "Closed"); updated = 1; }
                        else printf("\n%s[Invalid Status Option]%s\n", CLR_BRIGHT_RED, CLR_RESET);
                    }
                    break;
                }
            }

            if (updated) {
                oviSaveMissing(list, count);
                logAuditEvent(role == 1 ? "Admin" : "Volunteer", "Updated Missing-Person Record");
                printf("\n%s[Success]: Record #%d updated!%s\n", CLR_BRIGHT_GREEN, targetId, CLR_RESET);
            } else if (!found) {
                printf("\n%s[Error]: Record ID #%d not found!%s\n", CLR_BRIGHT_RED, targetId, CLR_RESET);
            }
            pauseScreen();
        }
    } while (actionChoice != 0);
}

void floodMissingMenu(int role) {
    if (role != 1 && !isFeatureEnabled("missing_feature")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: Missing-Person Records is currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int choice;
    do {
        clearScreen();
        printHeaderBox("POST-DISASTER: MISSING-PERSON REGISTRY",
                       "Report Missing Family Members & Track Rescue Sightings");
        printf(" %s[1]%s Report a Missing Person (Citizen / Volunteer / Admin)\n", CLR_TH_ACCENT, CLR_RESET);
        printf(" %s[2]%s View & Update Missing-Person Records (Volunteer / Admin)\n", CLR_TH_PRIMARY, CLR_RESET);
        printf(" %s[0]%s Back\n", CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BOLD CLR_BRIGHT_WHITE, CLR_RESET);
        choice = sdrmReadChoice();

        if (choice == 1) submitMissingReport();
        else if (choice == 2) viewAndManageMissingRecords(role);
        else if (choice != 0) { printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); }
    } while (choice != 0);
}

void floodPostDisasterMenu(int role) {
    floodMissingMenu(role);
}

// =========================================================
// PART 8: MAIN FLOOD MENU & WEATHER BRIDGE (PRO)
// =========================================================
static inline void oviGetFloodStats(int *total, int *active, int *resolved, int *highActive) {
    *total = *active = *resolved = *highActive = 0;
    seedDefaultSOS();
    FILE *fp = fopen("flood_sos.txt", "r");
    if (fp == NULL) return;

    struct FloodSOS s;
    while (fscanf(fp, "%d,%49[^,],%59[^,],%39[^,],%d,%119[^,],%14[^,],%49[^,],%24[^\n]\n",
                  &s.id, s.name, s.location, s.emergencyType, &s.affectedPeople,
                  s.details, s.priority, s.assignedVolunteer, s.status) == 9) {
        (*total)++;
        if (strcmp(s.status, "Resolved") == 0) (*resolved)++;
        else { (*active)++; if (strcmp(s.priority, "High") == 0) (*highActive)++; }
    }
    fclose(fp);
}

void floodMenu(int role) {
    if (role != 1 && !isFeatureEnabled("flood_module")) {
        clearScreen();
        printf("\n%s[Feature Disabled]: Flood Management is currently disabled by Admin.%s\n", CLR_BRIGHT_RED, CLR_RESET);
        pauseScreen();
        return;
    }

    int subChoice;
    do {
        setUITheme(THEME_FLOOD);
        clearScreen();
        printHeaderBox("FLOOD MANAGEMENT MODULE",
                       "Natural / Hydrological Disaster  |  Full Lifecycle + Dam Tracker");

        int total = 0, active = 0, resolved = 0, highActive = 0;
        oviGetFloodStats(&total, &active, &resolved, &highActive);
        int resPct = (total > 0) ? (resolved * 100) / total : 100;

        printf(" %sLive Status:%s SOS: %s%d%s | Active: %s%d%s | High: %s%d%s | Done: ",
               CLR_DIM, CLR_RESET, CLR_BRIGHT_WHITE, total, CLR_RESET,
               (active > 0 ? CLR_TH_ACCENT : CLR_BRIGHT_GREEN), active, CLR_RESET,
               (highActive > 0 ? CLR_BRIGHT_RED : CLR_BRIGHT_GREEN), highActive, CLR_RESET);
        printProgressBar(resPct, 12, 0);
        printf("\n");
        printDivider(70);

        printf(" %s[1]%s %sPre-Disaster%s    %s(Shelter Occupancy Bars & Volunteer Roster)%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        if (role == 1 || isFeatureEnabled("sos_feature")) {
            printf(" %s[2]%s %sDuring-Disaster%s %s(Auto-Sorted SOS Rescue Priority Queue)%s%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET,
                   (role == 1 && !isFeatureEnabled("sos_feature")) ? " [Hidden]" : "");
        }
        if (role == 1 || isFeatureEnabled("missing_feature")) {
            printf(" %s[3]%s %sPost-Disaster%s   %s(Missing-Person Registry & Sightings)%s%s\n",
                   CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET,
                   (role == 1 && !isFeatureEnabled("missing_feature")) ? " [Hidden]" : "");
        }
        printf(" %s[4]%s %sFlood Danger Zones & Historical Infographic%s %s[1988-2024]%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET, CLR_DIM, CLR_RESET);
        printf(" %s[5]%s %sEmbankment (Badh) Risk, Repair & Construction Tracker%s\n",
               CLR_TH_PRIMARY, CLR_RESET, CLR_WHITE, CLR_RESET);
        printf("\n %s[0]%s %sBack to Central Dashboard%s\n", CLR_DIM, CLR_RESET, CLR_DIM, CLR_RESET);
        printDivider(70);
        printf(" %sEnter choice:%s ", CLR_BRIGHT_WHITE, CLR_RESET);
        subChoice = sdrmReadChoice();

        if (subChoice == 1) floodPreDisasterMenu(role);
        else if (subChoice == 2 && (role == 1 || isFeatureEnabled("sos_feature"))) floodSOSMenu(role);
        else if (subChoice == 3 && (role == 1 || isFeatureEnabled("missing_feature"))) floodPostDisasterMenu(role);
        else if (subChoice == 4) floodAnalyticsMenu();
        else if (subChoice == 5) embankmentMenu(role);
        else if (subChoice != 0) { printf("\n%s[Error]: Invalid option!%s\n", CLR_BRIGHT_RED, CLR_RESET); pauseScreen(); }
    } while (subChoice != 0);

    setUITheme(THEME_MAIN);
}

void weatherMenu(int role) {
    weatherMenuPro(role);
}

#endif