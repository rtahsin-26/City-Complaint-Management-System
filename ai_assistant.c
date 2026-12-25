#include "ai_assistant.h"
#include "common.h"
#include "data.h"

static int hasKeyword(const char *text, const char *kw)
{
    return strstr(text, kw) != NULL;
}

static int hasAnyKeyword(const char *text, const char **kws, int count)
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (strstr(text, kws[i]) != NULL)
            return 1;
    }
    return 0;
}

static void showAreaComplaintStats(int onlyHighest)
{
    char uniqueAreas[MAX_COMPLAINTS][SIZE];
    int counts[MAX_COMPLAINTS] = {0};
    int uniqueCount = 0;
    int i, j, maxCount = 0;

    loadComplaints();
    if (complaintCount == 0)
    {
        puts("AI: No complaints have been recorded in any area yet (all counts are 0).");
        return;
    }

    for (i = 0; i < complaintCount; i++)
    {
        const char *loc = complaints[i].location[0] ? complaints[i].location : "Unknown";
        int found = -1;
        for (j = 0; j < uniqueCount; j++)
        {
            if (sameText(uniqueAreas[j], loc))
            {
                found = j;
                break;
            }
        }
        if (found == -1 && uniqueCount < MAX_COMPLAINTS)
        {
            snprintf(uniqueAreas[uniqueCount], SIZE, "%s", loc);
            counts[uniqueCount] = 1;
            if (1 > maxCount)
                maxCount = 1;
            uniqueCount++;
        }
        else if (found >= 0)
        {
            counts[found]++;
            if (counts[found] > maxCount)
                maxCount = counts[found];
        }
    }

    if (onlyHighest)
    {
        printf("AI: Highest problem area(s) with %d complaint(s):\n", maxCount);
        for (i = 0; i < uniqueCount; i++)
        {
            if (counts[i] == maxCount)
            {
                printf("    - %s (%d complaint%s)\n", uniqueAreas[i], counts[i], counts[i] > 1 ? "s" : "");
            }
        }
    }
    else
    {
        puts("AI: Area-wise complaint summary:");
        for (i = 0; i < uniqueCount; i++)
        {
            printf("    - %s : %d complaint%s\n", uniqueAreas[i], counts[i], counts[i] > 1 ? "s" : "");
        }
        printf("    Total complaints across all areas: %d\n", complaintCount);
    }
}

static void showOverallStatusStats(void)
{
    int i, solved = 0, inProgress = 0, pending = 0, verified = 0, notVerified = 0;
    loadComplaints();
    for (i = 0; i < complaintCount; i++)
    {
        if (complaints[i].verified)
            verified++;
        else
            notVerified++;

        if (sameText(complaints[i].status, "Problem Solved") || sameText(complaints[i].status, "Resolved"))
            solved++;
        else if (sameText(complaints[i].status, "Work in Progress") || sameText(complaints[i].status, "Working in Progress"))
            inProgress++;
        else
            pending++;
    }
    printf("AI: Current system complaint statistics:\n");
    printf("    - Total Complaints      : %d\n", complaintCount);
    printf("    - Verified              : %d | Not Verified : %d\n", verified, notVerified);
    printf("    - Solved                : %d | In Progress  : %d | Pending : %d\n", solved, inProgress, pending);
}

static int getCategoryBucket(const char *cat)
{
    if (sameText(cat, "Road") || sameText(cat, "Road & Transport") || sameText(cat, "Transport"))
        return 0; /* Road */
    if (sameText(cat, "Street Light") || sameText(cat, "Electricity") || sameText(cat, "Electricity / Street Light"))
        return 1; /* Street Light */
    if (sameText(cat, "Water") || sameText(cat, "Water Supply"))
        return 2; /* Water */
    if (sameText(cat, "Drainage"))
        return 3; /* Drainage */
    if (sameText(cat, "Waste") || sameText(cat, "Waste Management"))
        return 4; /* Waste */
    return 5;     /* Other */
}

static void showCategoryStats(int specificBucket)
{
    int counts[6] = {0};
    const char *names[6] = {
        "Road related",
        "Street Light related",
        "Water related",
        "Drainage related",
        "Waste related",
        "Other related"};
    int i;
    loadComplaints();

    for (i = 0; i < complaintCount; i++)
    {
        int b = getCategoryBucket(complaints[i].category);
        counts[b]++;
    }

    if (specificBucket >= 0 && specificBucket < 6)
    {
        printf("AI: %s problems recorded so far: %d\n", names[specificBucket], counts[specificBucket]);
    }
    else
    {
        puts("AI: Problem category-wise complaint count:");
        for (i = 0; i < 6; i++)
        {
            printf("    - %-22s : %d\n", names[i], counts[i]);
        }
        printf("    Total complaints          : %d\n", complaintCount);
    }
}

static void respondToQuery(const char *rawQuery, int role)
{
    char q[SIZE];
    const char *greetKws[] = {"hi", "hello", "hey", "assalamu", "salam"};
    const char *forgotKws[] = {"forgot", "reset", "recover", "harai", "vule", "bhule"};
    const char *submitKws[] = {"submit", "complain", "complaint", "report", "problem", "ovijog", "kivabe", "how to"};
    const char *registerKws[] = {"register", "registration", "signup", "sign up", "create account", "new account"};
    const char *loginKws[] = {"login", "log in", "sign in"};
    const char *statusKws[] = {"status", "track", "check", "progress", "solved", "pending", "verified"};
    const char *highestKws[] = {"most", "highest", "maximum", "max", "beshi", "bsi", "top"};
    const char *areaKws[] = {"area", "location", "place", "koyta", "koita", "count", "how many", "list", "summary"};
    const char *waterKws[] = {"water", "pani", "supply"};
    const char *roadKws[] = {"road", "transport", "rasta", "pothole"};
    const char *wasteKws[] = {"waste", "garbage", "trash", "moyla", "kachra"};
    const char *lightKws[] = {"street light", "streetlight", "light", "electricity", "bijli", "current"};
    const char *drainKws[] = {"drainage", "drain", "nala"};
    const char *otherKws[] = {"other", "others", "onno"};
    const char *catSummaryKws[] = {"category", "categories", "type", "types", "related", "koyta", "koita", "count", "how many"};

    snprintf(q, sizeof(q), "%s", rawQuery);
    lowerText(q);

    if (!q[0])
    {
        puts("AI: Please type your question, or type 'exit' to go back.");
        return;
    }

    /* Greeting */
    if (sameText(q, "hi") || sameText(q, "hello") || sameText(q, "hey") ||
        (strlen(q) <= 15 && hasAnyKeyword(q, greetKws, 5)))
    {
        puts("AI: Hello!! How can I help you?");
        return;
    }

    /* Forgot password query */
    if (hasAnyKeyword(q, forgotKws, 6) && (hasKeyword(q, "pass") || hasKeyword(q, "forgot") || hasKeyword(q, "reset")))
    {
        puts("AI: To reset a forgotten password, follow these steps:");
        puts("    1. Go to the Main Menu and choose '3. Forgot password'.");
        puts("    2. Enter your registered phone number or email address.");
        puts("    3. A 4-digit demo OTP will appear on your screen—enter that OTP.");
        puts("    4. Set a new password (must be 6 to 8 characters long).");
        return;
    }

    /* Admin or Department Staff analytics queries */
    if (role == 2 || role == 3)
    {
        int asksHighest = hasAnyKeyword(q, highestKws, 7);
        int asksArea = hasAnyKeyword(q, areaKws, 9);

        if (asksHighest && (asksArea || hasKeyword(q, "problem") || hasKeyword(q, "complain")))
        {
            showAreaComplaintStats(1);
            return;
        }
        if (hasAnyKeyword(q, waterKws, 3))
        {
            showCategoryStats(2);
            return;
        }
        if (hasAnyKeyword(q, roadKws, 4))
        {
            showCategoryStats(0);
            return;
        }
        if (hasAnyKeyword(q, wasteKws, 5))
        {
            showCategoryStats(4);
            return;
        }
        if (hasAnyKeyword(q, lightKws, 6))
        {
            showCategoryStats(1);
            return;
        }
        if (hasAnyKeyword(q, drainKws, 3))
        {
            showCategoryStats(3);
            return;
        }
        if (hasAnyKeyword(q, otherKws, 3))
        {
            showCategoryStats(5);
            return;
        }
        if (hasAnyKeyword(q, catSummaryKws, 9) && (hasKeyword(q, "problem") || hasKeyword(q, "complain") || hasKeyword(q, "category")))
        {
            showCategoryStats(-1);
            return;
        }
        if (asksArea)
        {
            showAreaComplaintStats(0);
            return;
        }
        if (hasAnyKeyword(q, statusKws, 7) && (hasKeyword(q, "total") || hasKeyword(q, "koyta") || hasKeyword(q, "how many") || hasKeyword(q, "summary") || hasKeyword(q, "status")))
        {
            showOverallStatusStats();
            return;
        }
        if (role == 2 && (hasKeyword(q, "verify") || hasKeyword(q, "assign")))
        {
            puts("AI: In the Admin Portal, select '2. Verify and assign a complaint' to verify unverified complaints and assign them to the right department (Road & Transport, Electricity, Water Supply, Drainage, Waste Management, or Other).");
            return;
        }
        if (role == 3 && (hasKeyword(q, "update") || hasKeyword(q, "work") || hasKeyword(q, "solve")))
        {
            puts("AI: In the Department Staff Portal, choose '1. View assigned complaints' to see verified tasks for your department, and '2. Update complaint status' to mark them as 'Work in Progress' or 'Problem Solved'.");
            return;
        }
    }

    /* Citizen or general queries about submitting a complaint */
    if (hasAnyKeyword(q, submitKws, 8))
    {
        if (role == 2 || role == 3)
        {
            puts("AI: Citizens submit complaints by logging into the Citizen Menu, choosing '1. Submit complaint', selecting a category (Road/Street Light/Water/Drainage/Waste/Other), entering location and problem details, and submitting.");
            puts("    Tip: You can also ask me 'which area has the most problems?' or 'how many complaints in each area?'.");
        }
        else
        {
            puts("AI: To submit a problem/complaint through this system, follow these steps:");
            puts("    1. First, log in from the Main Menu ('2. Citizen login'). If you don't have an account, register first ('1. Citizen registration').");
            puts("    2. From the Citizen Menu, select '1. Submit complaint'.");
            puts("    3. Choose the matching category/department (Road, Street Light, Water, Drainage, Waste, or Other).");
            puts("    4. Enter a short title, exact location details, and full description of the problem, then submit.");
            puts("    5. After submitting, you can also share your feedback rating (Happy/Unhappy/Neutral).");
        }
        return;
    }

    /* Registration help */
    if (hasAnyKeyword(q, registerKws, 6))
    {
        puts("AI: To create a new Citizen account:");
        puts("    1. Select '1. Citizen registration' from the Main Menu.");
        puts("    2. Enter your full name, phone number, email address, and a 6-8 character password.");
        puts("    3. Once registered, use your credentials to log in and submit complaints.");
        return;
    }

    /* Login help */
    if (hasAnyKeyword(q, loginKws, 3))
    {
        puts("AI: From the Main Menu, choose '2. Citizen login' and enter your registered username, phone number, or email along with your password.");
        return;
    }

    /* Status check help for citizens */
    if (hasAnyKeyword(q, statusKws, 7))
    {
        puts("AI: After logging into the Citizen Menu, select '2. View my complaints' or '4. Check complaint status' and enter your Complaint ID to see whether it is Pending, Work in Progress, or Problem Solved.");
        return;
    }

    /* Fallback helpful guidance based on role */
    if (role == 2 || role == 3)
    {
        puts("AI: I didn't quite catch that. You can ask me things like:");
        puts("    - 'Kon area te koyta problem?' (Area-wise complaint count)");
        puts("    - 'Kon area te problem sob theke beshi?' (Highest complaint area)");
        puts("    - 'Water / Road / Waste / Street Light / Other related koyta problem?'");
        puts("    - 'Total solved and pending status dekhao'");
    }
    else
    {
        puts("AI: I'm here to help you use the City Complaint Management System! You can ask me:");
        puts("    - 'Ami ekta problem submit korte chai, kivabe korbo?'");
        puts("    - 'Forgot password dile ki korbo?'");
        puts("    - 'How to register or check my complaint status?'");
    }
}

void aiAssistantMenu(int role)
{
    char input[SIZE];
    puts("\n======================================================");
    puts("              SMART SYSTEM AI ASSISTANT               ");
    puts("======================================================");
    puts("Type 'exit' or 'back' anytime to return to the menu.\n");
    puts("AI: Hello!! How can I help you?");

    while (1)
    {
        readLine("\nYou: ", input, SIZE);
        if (sameText(input, "exit") || sameText(input, "back") || sameText(input, "quit") || sameText(input, "0"))
        {
            puts("AI: Thank you! Returning to the previous menu.");
            break;
        }
        respondToQuery(input, role);
    }
}