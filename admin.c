#include "admin.h"
#include "common.h"
#include "data.h"
#include "complaint.h"
#include "ai_assistant.h"

#define AREA_COUNT 25
#define CATEGORY_COUNT 6

static const char *areas[AREA_COUNT] = {
    "Ashulia", "Banani", "Bangla-Motor", "Bashundhara", "Bijoy Sharani",
    "Daffodil Smart City", "Dhaka Cantonment", "Dhanmondi", "Diabari",
    "Farmgate", "Gabtoli", "Gulshan", "Jatrabari", "Kallyanpur",
    "Manik Mia Avenue", "Mirpur", "Mohakhali", "Mohammadpur", "New-Market",
    "Savar", "Sayedabad", "Science-Lab", "Shahbag", "Shyamoli", "Sonir Akhra",
};

static int containsText(const char *source, const char *part) {
    char a[SIZE], b[SIZE];
    snprintf(a, sizeof(a), "%s", source);
    snprintf(b, sizeof(b), "%s", part);
    lowerText(a);
    lowerText(b);
    return strstr(a, b) != NULL;
}

static int isSolved(const Complaint *c) {
    return sameText(c->status, "Problem Solved") ||
           sameText(c->status, "Resolved");
}

static int isInProgress(const Complaint *c) {
    return sameText(c->status, "Work in Progress") ||
           sameText(c->status, "Working in Progress");
}

static int findAreaIndex(const char *location) {
    int i;
    for (i = 0; i < AREA_COUNT; i++) {
        if (sameText(location, areas[i]) || containsText(location, areas[i]))
            return i;
    }
    return -1;
}

static int categoryIndex(const char *category) {
    if (sameText(category, "Road") || sameText(category, "Road & Transport") ||
        sameText(category, "Transport"))
        return 0;
    if (sameText(category, "Street Light") || sameText(category, "Electricity") ||
        sameText(category, "Electricity / Street Light"))
        return 1;
    if (sameText(category, "Water") || sameText(category, "Water Supply"))
        return 2;
    if (sameText(category, "Drainage"))
        return 3;
    if (sameText(category, "Waste") || sameText(category, "Waste Management"))
        return 4;
    return 5;
}

static const char *categoryNames[CATEGORY_COUNT] = {
    "Road & Transport", "Electricity / Street Light", "Water Supply",
    "Drainage", "Waste Management", "Other"
};

static void showAreaBaseSummary(void) {
    int total[AREA_COUNT] = {0};
    int solved[AREA_COUNT] = {0};
    int progress[AREA_COUNT] = {0};
    int i, area;
    loadComplaints();

    puts("\n============================== AREA BASE SUMMARY ==============================");
    printf("%-25s %12s %15s %15s\n", "Area", "Solved", "In Progress", "Citizen Complaints");
    puts("--------------------------------------------------------------------------------");
    for (i = 0; i < complaintCount; i++) {
        area = findAreaIndex(complaints[i].location);
        if (area >= 0) {
            total[area]++;
            if (isSolved(&complaints[i])) solved[area]++;
            if (isInProgress(&complaints[i])) progress[area]++;
        }
    }
    for (i = 0; i < AREA_COUNT; i++) {
        printf("%-25s %12d %15d %15d\n",
               areas[i], solved[i], progress[i], total[i]);
    }
    puts("--------------------------------------------------------------------------------");
    puts("Note: Citizen Complaints means the total number of complaints recorded for that area.");
}

static void showProblemCategorySummary(void) {
    int i, j, cat, first;
    char locations[MAX_COMPLAINTS][SIZE];
    int counts[CATEGORY_COUNT] = {0};

    loadComplaints();
    puts("\n==================== PROBLEM CATEGORY SUMMARY ACCORDING TO AREA ====================");
    for (cat = 0; cat < CATEGORY_COUNT; cat++) {
        int locationCount = 0;
        printf("\n%s: ", categoryNames[cat]);
        first = 1;
        for (i = 0; i < complaintCount; i++) {
            if (categoryIndex(complaints[i].category) != cat) continue;
            for (j = 0; j < locationCount; j++)
                if (sameText(locations[j], complaints[i].location)) break;
            if (j == locationCount && locationCount < MAX_COMPLAINTS) {
                snprintf(locations[locationCount++], SIZE, "%s", complaints[i].location);
                if (!first) printf(", ");
                printf("%s", complaints[i].location[0] ? complaints[i].location : "Unknown area");
                first = 0;
            }
            counts[cat]++;
        }
        if (first) printf("No complaints recorded");
        printf("  |  Complaints: %d\n", counts[cat]);
    }
    puts("=====================================================================================");
}

static void showCitizensFeedback(void) {
    char answer[16];
    int i, happy = 0, unhappy = 0, neutral = 0;
    loadFeedback();
    for (i = 0; i < feedbackCount; i++) {
        if (feedbacks[i].rating == 1) happy++;
        else if (feedbacks[i].rating == 2) unhappy++;
        else if (feedbacks[i].rating == 3) neutral++;
    }

    puts("\n================ CITIZENS FEEDBACK AFTER USING THIS SYSTEM ================");
    printf("Happy     : %d\n", happy);
    printf("Unhappy   : %d\n", unhappy);
    printf("Neutral   : %d\n", neutral);
    readLine("Type (y) to see in details or type (Enter) to continue: ", answer, sizeof(answer));
    if (sameText(answer, "y")) {
        puts("\n---------------- DETAILED CITIZENS FEEDBACK ----------------");
        if (feedbackCount == 0) {
            puts("No citizen feedback has been submitted yet.");
        } else {
            for (i = 0; i < feedbackCount; i++) {
                const char *rating = feedbacks[i].rating == 1 ? "Happy" :
                                     feedbacks[i].rating == 2 ? "Unhappy" : "Neutral";
                printf("\nComplaint ID : %d\nCitizen ID   : %d\nRating       : %s\nFeedback     : %s\n",
                       feedbacks[i].complaintId, feedbacks[i].citizenId, rating,
                       feedbacks[i].comment[0] ? feedbacks[i].comment : "No additional comment");
            }
        }
        puts("------------------------------------------------------------");
    }
    puts("============================================================================");
}

void showDashboard(void) {
    int i, total, verified = 0, notVerified = 0, solved = 0, inProgress = 0;
    loadComplaints();
    total = complaintCount;
    for (i = 0; i < total; i++) {
        if (complaints[i].verified) verified++;
        else notVerified++;
        if (isSolved(&complaints[i])) solved++;
        if (isInProgress(&complaints[i])) inProgress++;
    }

    puts("\n========================== ADMIN DASHBOARD ==========================");
    puts("-------------------------- COMPLAINTS SUMMARY -----------------------");
    printf("%-28s : %d\n", "Total Complaints", total);
    printf("%-28s : %d\n", "Solved Complaints", solved);
    printf("%-28s : %d\n", "Verified Complaints", verified);
    printf("%-28s : %d\n", "Not Verified Complaints", notVerified);
    printf("%-28s : %d\n", "Working in Progress", inProgress);
    puts("======================================================================");

    showAreaBaseSummary();
    showProblemCategorySummary();
    showCitizensFeedback();
}

void showComplaintList(void) {
    int i;
    loadComplaints();
    puts("\n========== ALL COMPLAINTS ==========");
    if (!complaintCount) { puts("No complaints found."); return; }
    for (i = 0; i < complaintCount; i++) {
        printf("\n[%d]", i + 1);
        printComplaint(complaints[i]);
    }
}

int chooseComplaint(void) {
    int n;
    showComplaintList();
    if (!complaintCount) return -1;
    n = readInt("\nSelect complaint serial number (0 to cancel): ");
    if (n == 0) return -1;
    if (n < 1 || n > complaintCount) { puts("Invalid selection."); return -1; }
    return complaints[n - 1].id;
}

static int chooseUnverifiedComplaint(void) {
    int i, n, shown = 0;
    loadComplaints();
    puts("\n========== NOT VERIFIED COMPLAINTS ==========");
    for (i = 0; i < complaintCount; i++) {
        if (!complaints[i].verified) {
            shown++;
            printf("\n[%d] Complaint ID: %d | %s | %s | %s\n",
                   shown, complaints[i].id, complaints[i].category,
                   complaints[i].location, complaints[i].status);
            printf("Title: %s\nDescription: %s\n", complaints[i].title, complaints[i].description);
        }
    }
    if (!shown) {
        puts("There are no not verified complaints to verify or assign.");
        return -1;
    }
    n = readInt("\nSelect complaint serial number (0 to cancel): ");
    if (n == 0) return -1;
    if (n < 1 || n > shown) { puts("Invalid selection."); return -1; }

    shown = 0;
    for (i = 0; i < complaintCount; i++) {
        if (!complaints[i].verified && ++shown == n) return complaints[i].id;
    }
    return -1;
}

void verifyAndAssign(void) {
    int id, i, choice, found = 0;
    char dept[SIZE];
    Complaint c;

    id = chooseUnverifiedComplaint();
    if (id < 0) return;
    loadComplaints();
    for (i = 0; i < complaintCount; i++)
        if (complaints[i].id == id) { c = complaints[i]; found = 1; break; }
    if (!found || c.verified) return;

    printf("\nSelected complaint: %s\nCurrent verification: Not verified\n", c.title);
    puts("\nChoose department:\n1. Road & Transport\n2. Electricity / Street Light\n3. Water Supply\n4. Drainage\n5. Waste Management\n6. Other");
    choice = readInt("Department: ");
    switch (choice) {
        case 1: strcpy(dept, "Road & Transport"); break;
        case 2: strcpy(dept, "Electricity / Street Light"); break;
        case 3: strcpy(dept, "Water Supply"); break;
        case 4: strcpy(dept, "Drainage"); break;
        case 5: strcpy(dept, "Waste Management"); break;
        case 6: readLine("Enter department name: ", dept, SIZE); break;
        default: puts("Invalid department choice."); return;
    }
    if (!dept[0]) { puts("Department name is required."); return; }
    c.verified = 1;
    strcpy(c.department, dept);
    if (!isSolved(&c)) strcpy(c.status, "Work in Progress");
    if (updateComplaint(c)) {
        Department d;
        int exists = 0;
        puts("Complaint verified and assigned successfully.");
        loadDepartments();
        for (i = 0; i < departmentCount; i++)
            if (sameText(departments[i].name, dept)) exists = 1;
        if (!exists) { d.id = nextDepartmentId(); strcpy(d.name, dept); saveDepartment(d); }
    } else puts("Could not update complaint.");
}

void updateStatusFromList(void) {
    int id, ch, i;
    Complaint c;
    id = chooseComplaint();
    if (id < 0) return;
    loadComplaints();
    for (i = 0; i < complaintCount; i++) if (complaints[i].id == id) { c = complaints[i]; break; }
    puts("1. Pending\n2. Work in Progress\n3. Problem Solved");
    ch = readInt("New status: ");
    if (ch == 1) strcpy(c.status, "Pending");
    else if (ch == 2) strcpy(c.status, "Work in Progress");
    else if (ch == 3) strcpy(c.status, "Problem Solved");
    else { puts("Invalid status."); return; }
    if (updateComplaint(c)) puts("Status updated."); else puts("Update failed.");
}

void editComplaintFromList(void) {
    int id, i;
    Complaint c;
    char v[SIZE];
    id = chooseComplaint();
    if (id < 0) return;
    loadComplaints();
    for (i = 0; i < complaintCount; i++) if (complaints[i].id == id) { c = complaints[i]; break; }
    puts("Leave blank to keep the current value.");
    readLine("New title: ", v, SIZE); if (v[0]) strcpy(c.title, v);
    readLine("New category: ", v, SIZE); if (v[0]) strcpy(c.category, v);
    readLine("New location: ", v, SIZE); if (v[0]) strcpy(c.location, v);
    readLine("New description: ", v, SIZE); if (v[0]) strcpy(c.description, v);
    if (updateComplaint(c)) puts("Complaint updated."); else puts("Could not update complaint.");
}

void deleteComplaintFromList(void) {
    int id = chooseComplaint();
    if (id < 0) return;
    if (deleteComplaint(id)) puts("Complaint deleted."); else puts("Complaint not found.");
}

void adminMenu(void) {
    char phone[SIZE], password[SIZE], otp[20], entered[SIZE];
    int code, ch;
    readLine("Admin phone: ", phone, SIZE);
    readLine("Admin password: ", password, SIZE);
    if (strcmp(phone, "01700000000") || strcmp(password, "admin123")) {
        puts("Invalid admin credentials."); return;
    }
    code = 1000 + rand() % 9000;
    sprintf(otp, "%d", code);
    printf("Demo OTP (not sent by SMS): %s\n", otp);
    readLine("Enter OTP: ", entered, SIZE);
    if (strcmp(entered, otp)) { puts("OTP verification failed."); return; }
    puts("Admin login successful.");
    do {
        showDashboard();
        puts("\n========== ADMIN PORTAL ==========\n1. View all complaints\n2. Verify and assign a complaint (not verified only)\n3. Search complaint by ID\n4. Edit complaint details\n5. Update complaint status\n6. Delete inappropriate complaint\n7. Ask AI Assistant\n0. Logout");
        ch = readInt("Choice: ");
        switch (ch) {
            case 1: showComplaintList(); break;
            case 2: verifyAndAssign(); break;
            case 3: searchComplaint(0, 0); break;
            case 4: editComplaintFromList(); break;
            case 5: updateStatusFromList(); break;
            case 6: deleteComplaintFromList(); break;
            case 7: aiAssistantMenu(2); break;
            case 0: puts("Admin logged out."); break;
            default: puts("Invalid choice.");
        }
        if (ch != 0 && ch != 7) pauseScreen();
    } while (ch != 0);
}
