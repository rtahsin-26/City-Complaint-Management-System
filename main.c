#include "common.h"
#include "data.h"
#include "citizen.h"
#include "complaint.h"
#include "admin.h"
#include "department.h"
#include "ai_assistant.h"
int main(void) {
    int choice; Citizen currentCitizen; ensureDataFiles(); srand((unsigned int)time(NULL));
    do {
        puts("\n============================================\n       CITY COMPLAINT MANAGEMENT SYSTEM\n============================================");
        puts("1. Citizen registration\n2. Citizen login\n3. Forgot password\n4. Public complaint interface\n5. Admin login\n6. Department staff portal\n7. Ask AI Assistant\n0. Exit");
        choice=readInt("Enter your choice: ");
        switch(choice) {
            case 1: citizenRegister(); pauseScreen(); break;
            case 2: if(citizenLogin(&currentCitizen)) citizenMenu(currentCitizen); else pauseScreen(); break;
            case 3: citizenForgotPassword(); pauseScreen(); break;
            case 4: publicComplaintInterface(); pauseScreen(); break;
            case 5: adminMenu(); break;
            case 6: departmentMenu(); break;
            case 7: aiAssistantMenu(1); break;
            case 0: puts("Thank you for using the system."); break;
            default: puts("Invalid choice. Try again."); pauseScreen();
        }
    } while(choice!=0); return 0;
}
