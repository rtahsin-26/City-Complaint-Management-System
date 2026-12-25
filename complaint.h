#ifndef COMPLAINT_H
#define COMPLAINT_H
#include "common.h"
void printComplaint(Complaint c); void submitComplaint(Citizen citizen); void viewMyComplaints(Citizen c); void searchComplaint(int ownOnly,int citizenId); void checkComplaintStatus(int citizenId); void publicComplaintInterface(void);
#endif
