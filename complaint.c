#include "complaint.h"
#include "data.h"
void printComplaint(Complaint c) {
    printf("\nComplaint ID : %d\nCategory     : %s\nTitle        : %s\nLocation     : %s\nDescription  : %s\nDepartment   : %s\nStatus       : %s\nVerification : %s\n",
        c.id,c.category,c.title,c.location,c.description,c.department[0]?c.department:"Not assigned",c.status,c.verified?"Verified":"Not verified");
}

void submitComplaint(Citizen citizen) {
    Complaint c; c.id=nextComplaintId();c.citizenId=citizen.id;c.verified=0;
    puts("\n--- Submit a Complaint ---");
    readLine("Category (Road/Street Light/Water/Drainage/Waste/Other): ",c.category,SIZE);
    readLine("Short title: ",c.title,SIZE);readLine("Location: ",c.location,SIZE);readLine("Full description: ",c.description,SIZE);
    c.department[0]=0;strcpy(c.status,"Pending");
    if(!c.category[0]||!c.title[0]||!c.location[0]||!c.description[0]){puts("All complaint fields are required.");return;}
    if(strchr(c.category,'|')||strchr(c.title,'|')||strchr(c.location,'|')||strchr(c.description,'|')){puts("The | character is not allowed in fields.");return;}
    if (saveComplaint(c)) {
        Feedback feedback;
        int rating;
        char extra[SIZE];
        printf("Complaint submitted successfully! Your Complaint ID is %d\n", c.id);
        puts("\n--- Citizen Feedback ---");
        puts("How satisfied are you with our system?\n1. Happy\n2. Unhappy\n3. Neutral");
        rating = readInt("Enter your choice: ");
        if (rating < 1 || rating > 3) {
            puts("Invalid rating. You can provide feedback later when this option is available.");
            return;
        }
        feedback.complaintId = c.id;
        feedback.citizenId = citizen.id;
        feedback.rating = rating;
        feedback.comment[0] = '\0';
        readLine("Would you like to add detailed feedback? (y/n): ", extra, SIZE);
        if (sameText(extra, "y") || sameText(extra, "yes")) {
            readLine("Write your feedback: ", feedback.comment, SIZE);
            if (strchr(feedback.comment, '|')) {
                puts("The | character is not allowed. Your rating will be saved without the comment.");
                feedback.comment[0] = '\0';
            }
        }
        if (saveFeedback(feedback)) puts("Thank you! Your feedback has been recorded.");
        else puts("Your complaint was saved, but feedback could not be recorded.");
    } else {
        puts("Could not save complaint.");
    }
}

void viewMyComplaints(Citizen c) {
    int i,found=0;loadComplaints();puts("\n--- My Complaints ---");
    for(i=0;i<complaintCount;i++)if(complaints[i].citizenId==c.id){printComplaint(complaints[i]);found=1;}
    if(!found)puts("You have not submitted any complaints yet.");
}

void searchComplaint(int ownOnly,int citizenId) {
    int id,i;id=readInt("Enter complaint ID: ");loadComplaints();
    for(i=0;i<complaintCount;i++)if(complaints[i].id==id&&(!ownOnly||complaints[i].citizenId==citizenId)){printComplaint(complaints[i]);return;}
    puts("Complaint not found or you do not have permission to view it.");
}

void checkComplaintStatus(int citizenId) {
    int id,i;id=readInt("Enter your complaint ID: ");loadComplaints();
    for(i=0;i<complaintCount;i++)if(complaints[i].id==id&&complaints[i].citizenId==citizenId){printf("Complaint %d status: %s\n",id,complaints[i].status);return;}
    puts("Your complaint was not found.");
}

void publicComplaintInterface(void) {
    int i,found=0;loadComplaints();puts("\n--- Public Complaints (verified only) ---");
    for(i=0;i<complaintCount;i++)if(complaints[i].verified){printf("\nID: %d | %s | %s | %s\nTitle: %s\n",complaints[i].id,complaints[i].category,complaints[i].location,complaints[i].status,complaints[i].title);found=1;}
    if(!found)puts("No verified complaints available.");
}
