#include "citizen.h"
#include "data.h"
#include "complaint.h"
#include "ai_assistant.h"
static int validPassword(const char *p) { int n=(int)strlen(p); return n>=6 && n<=8; }
void citizenRegister(void) {
    Citizen c; int i; c.id=nextCitizenId();
    puts("\n--- Citizen Registration ---");
    readLine("Full name: ",c.name,SIZE); readLine("Phone number: ",c.phone,SIZE);
    readLine("Email address: ",c.email,SIZE); readLine("Create password (6-8 characters): ",c.password,SIZE);
    if(!c.name[0]||!c.phone[0]||!c.email[0]||!validPassword(c.password)){puts("Registration failed. All fields are required and password must be 6-8 characters.");return;}
    loadCitizens(); for(i=0;i<citizenCount;i++)if(!strcmp(citizens[i].phone,c.phone)||!strcmp(citizens[i].email,c.email)){puts("This phone number or email is already registered.");return;}
    if(saveCitizen(c))printf("Registration successful! Your Citizen ID is %d\n",c.id); else puts("Could not save citizen data. Check the data folder.");
}

void citizenForgotPassword(void) {
    char identity[SIZE],otp[20],entered[SIZE],newPassword[SIZE]; int i,code;
    readLine("Registered phone or email: ",identity,SIZE); loadCitizens();
    for(i=0;i<citizenCount;i++)if(!strcmp(citizens[i].phone,identity)||!strcmp(citizens[i].email,identity)){
        code=1000+rand()%9000; sprintf(otp,"%d",code);
        printf("Demo OTP (not sent by SMS/email): %s\n",otp);
        readLine("Enter OTP: ",entered,SIZE); if(strcmp(entered,otp)){puts("OTP verification failed.");return;}
        readLine("New password (6-8 characters): ",newPassword,SIZE);
        if(!validPassword(newPassword)){puts("Password must be 6-8 characters.");return;}
        strcpy(citizens[i].password,newPassword);
        if(updateCitizen(citizens[i]))puts("Password reset successful.");else puts("Could not update password.");return;
    }
    puts("No account found with that phone/email.");
}

int citizenLogin(Citizen *loggedIn) {
    char identity[SIZE],password[SIZE]; int i;
    readLine("Username / phone / email: ",identity,SIZE); readLine("Password: ",password,SIZE); loadCitizens();
    for(i=0;i<citizenCount;i++)if((!strcmp(citizens[i].name,identity)||!strcmp(citizens[i].phone,identity)||!strcmp(citizens[i].email,identity))&&!strcmp(citizens[i].password,password)){
        *loggedIn=citizens[i]; printf("Login successful. Welcome, %s!\n",loggedIn->name);return 1;
    }
    puts("Incorrect login details.");return 0;
}

void viewProfile(Citizen c) { printf("\n--- Your Profile ---\nCitizen ID : %d\nName       : %s\nPhone      : %s\nEmail      : %s\n",c.id,c.name,c.phone,c.email); }

void citizenMenu(Citizen c) {
    int ch;do {
        puts("\n===== CITIZEN MENU =====\n1. Submit complaint\n2. View my complaints\n3. Search complaint by ID\n4. Check complaint status\n5. View profile\n6. Ask AI Assistant\n0. Logout");
        ch=readInt("Choice: ");
        switch(ch){case 1:submitComplaint(c);break;case 2:viewMyComplaints(c);break;case 3:searchComplaint(1,c.id);break;case 4:checkComplaintStatus(c.id);break;case 5:viewProfile(c);break;case 6:aiAssistantMenu(1);break;case 0:puts("Logged out.");break;default:puts("Invalid choice.");}
        if(ch!=0 && ch!=6)pauseScreen();
    }while(ch!=0);
}
