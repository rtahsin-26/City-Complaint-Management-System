#include "department.h"
#include "common.h"
#include "data.h"
#include "complaint.h"
#include "ai_assistant.h"
void departmentMenu(void) {
    char dept[SIZE];int ch,i;Complaint assigned[MAX_COMPLAINTS];int count;
    puts("\n--- Department Staff Portal ---");readLine("Enter your department name: ",dept,SIZE);if(!dept[0]){puts("Department name is required.");return;}
    do {
        printf("\n===== %s DEPARTMENT =====\n1. View assigned complaints\n2. Update complaint status\n3. Ask AI Assistant\n0. Back\n",dept);ch=readInt("Choice: ");
        loadComplaints();count=0;
        for(i=0;i<complaintCount;i++)if(complaints[i].verified&&sameText(complaints[i].department,dept))assigned[count++]=complaints[i];
        if(ch==1){if(!count)puts("No complaints assigned to this department.");for(i=0;i<count;i++){printf("\nComplaint ID: %d | %s | %s | %s\nTitle: %s\nDetails: %s\n",assigned[i].id,assigned[i].category,assigned[i].location,assigned[i].status,assigned[i].title,assigned[i].description);}}
        else if(ch==2){int n,k;if(!count){puts("No assigned complaints found.");}else{puts("\nAssigned complaints:");for(i=0;i<count;i++)printf("%d. %s | ID: %d | Status: %s\n",i+1,assigned[i].title,assigned[i].id,assigned[i].status);n=readInt("Select complaint number (0 to cancel): ");if(n>0&&n<=count){Complaint c=assigned[n-1];puts("1. Work in Progress\n2. Problem Solved");k=readInt("New status: ");if(k==1)strcpy(c.status,"Work in Progress");else if(k==2)strcpy(c.status,"Problem Solved");else{puts("Invalid choice.");goto dept_pause;}if(updateComplaint(c))puts("Complaint status updated.");else puts("Could not update complaint.");}else if(n!=0)puts("Invalid selection.");}}
        else if(ch==3){aiAssistantMenu(3);continue;}else if(ch!=0)puts("Invalid choice.");
        dept_pause: if(ch!=0)pauseScreen();
    }while(ch!=0);
}
