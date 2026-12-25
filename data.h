#ifndef DATA_H
#define DATA_H
#include "common.h"
#define CITIZEN_FILE "data/citizens.txt"
#define COMPLAINT_FILE "data/complaints.txt"
#define DEPARTMENT_FILE "data/departments.txt"
#define FEEDBACK_FILE "data/feedback.txt"
extern Citizen citizens[MAX_CITIZENS]; extern Complaint complaints[MAX_COMPLAINTS]; extern Department departments[MAX_DEPARTMENTS];
extern Feedback feedbacks[MAX_COMPLAINTS];
extern int citizenCount, complaintCount, departmentCount, feedbackCount;
void ensureDataFiles(void); void loadCitizens(void); void loadComplaints(void); void loadDepartments(void); void loadFeedback(void);
int nextCitizenId(void); int nextComplaintId(void); int nextDepartmentId(void);
int saveCitizen(Citizen c); int updateCitizen(Citizen c); int saveComplaint(Complaint c); int writeComplaints(void); int updateComplaint(Complaint c); int deleteComplaint(int id); int saveDepartment(Department d); int saveFeedback(Feedback f); int feedbackExistsForComplaint(int complaintId);
#endif
