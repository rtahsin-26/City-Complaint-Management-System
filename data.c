#include "data.h"
Citizen citizens[MAX_CITIZENS]; Complaint complaints[MAX_COMPLAINTS]; Department departments[MAX_DEPARTMENTS];
Feedback feedbacks[MAX_COMPLAINTS];
int citizenCount=0, complaintCount=0, departmentCount=0, feedbackCount=0;
void ensureDataFiles(void) {
    FILE *f;
    f=fopen(CITIZEN_FILE,"a"); if(f) fclose(f);
    f=fopen(COMPLAINT_FILE,"a"); if(f) fclose(f);
    f=fopen(DEPARTMENT_FILE,"a"); if(f) fclose(f);
    f=fopen(FEEDBACK_FILE,"a"); if(f) fclose(f);
}

void loadCitizens(void) {
    FILE *f=fopen(CITIZEN_FILE,"r"); char line[1200];
    citizenCount=0; if(!f) return;
    while(fgets(line,sizeof(line),f) && citizenCount<MAX_CITIZENS) {
        Citizen c; char *p;
        line[strcspn(line,"\r\n")]=0;
        p=strtok(line,"|"); if(!p) continue; c.id=atoi(p);
        p=strtok(NULL,"|"); if(!p) continue; strcpy(c.name,p);
        p=strtok(NULL,"|"); if(!p) continue; strcpy(c.phone,p);
        p=strtok(NULL,"|"); if(!p) continue; strcpy(c.email,p);
        p=strtok(NULL,"|"); if(!p) continue; strcpy(c.password,p);
        citizens[citizenCount++]=c;
    }
    fclose(f);
}

void loadComplaints(void) {
    FILE *f = fopen(COMPLAINT_FILE, "r");
    char line[1800];
    complaintCount = 0;
    if (!f) return;

    while (fgets(line, sizeof(line), f) && complaintCount < MAX_COMPLAINTS) {
        char *fields[9];
        char *p;
        int fieldCount = 0;
        Complaint c;

        line[strcspn(line, "\r\n")] = '\0';
        p = line;
        fields[fieldCount++] = p;
        while (*p && fieldCount < 9) {
            if (*p == '|') {
                *p = '\0';
                fields[fieldCount++] = p + 1;
            }
            p++;
        }
        if (fieldCount != 9) continue;

        c.id = atoi(fields[0]);
        c.citizenId = atoi(fields[1]);
        snprintf(c.category, sizeof(c.category), "%s", fields[2]);
        snprintf(c.title, sizeof(c.title), "%s", fields[3]);
        snprintf(c.location, sizeof(c.location), "%s", fields[4]);
        snprintf(c.description, sizeof(c.description), "%s", fields[5]);
        snprintf(c.department, sizeof(c.department), "%s", fields[6]);
        snprintf(c.status, sizeof(c.status), "%s", fields[7]);
        c.verified = atoi(fields[8]);
        complaints[complaintCount++] = c;
    }
    fclose(f);
}

void loadDepartments(void) {
    FILE *f=fopen(DEPARTMENT_FILE,"r"); char line[600];
    departmentCount=0; if(!f) return;
    while(fgets(line,sizeof(line),f) && departmentCount<MAX_DEPARTMENTS) {
        Department d; char *p;
        line[strcspn(line,"\r\n")]=0;
        p=strtok(line,"|"); if(!p) continue; d.id=atoi(p);
        p=strtok(NULL,"|"); if(!p) continue; strcpy(d.name,p);
        departments[departmentCount++]=d;
    }
    fclose(f);
}

int nextCitizenId(void) { int i,m=999; loadCitizens(); for(i=0;i<citizenCount;i++) if(citizens[i].id>m)m=citizens[i].id; return m+1; }

int nextComplaintId(void) { int i,m=4999; loadComplaints(); for(i=0;i<complaintCount;i++) if(complaints[i].id>m)m=complaints[i].id; return m+1; }

int nextDepartmentId(void) { int i,m=0; loadDepartments(); for(i=0;i<departmentCount;i++) if(departments[i].id>m)m=departments[i].id; return m+1; }

int saveCitizen(Citizen c) {
    FILE *f=fopen(CITIZEN_FILE,"a"); if(!f)return 0;
    fprintf(f,"%d|%s|%s|%s|%s\n",c.id,c.name,c.phone,c.email,c.password); fclose(f); return 1;
}

int updateCitizen(Citizen target) {
    int i,found=0; FILE *f;
    loadCitizens(); for(i=0;i<citizenCount;i++) if(citizens[i].id==target.id){citizens[i]=target;found=1;}
    if (!found) return 0;
    f = fopen(CITIZEN_FILE, "w");
    if (!f) return 0;
    for(i=0;i<citizenCount;i++)fprintf(f,"%d|%s|%s|%s|%s\n",citizens[i].id,citizens[i].name,citizens[i].phone,citizens[i].email,citizens[i].password);
    fclose(f); return 1;
}

int saveComplaint(Complaint c) {
    FILE *f=fopen(COMPLAINT_FILE,"a"); if(!f)return 0;
    fprintf(f,"%d|%d|%s|%s|%s|%s|%s|%s|%d\n",c.id,c.citizenId,c.category,c.title,c.location,c.description,c.department,c.status,c.verified);
    fclose(f); return 1;
}

int writeComplaints(void) {
    int i; FILE *f=fopen(COMPLAINT_FILE,"w"); if(!f)return 0;
    for(i=0;i<complaintCount;i++)fprintf(f,"%d|%d|%s|%s|%s|%s|%s|%s|%d\n",complaints[i].id,complaints[i].citizenId,complaints[i].category,complaints[i].title,complaints[i].location,complaints[i].description,complaints[i].department,complaints[i].status,complaints[i].verified);
    fclose(f); return 1;
}

int updateComplaint(Complaint target) {
    int i,found=0; loadComplaints();
    for(i=0;i<complaintCount;i++)if(complaints[i].id==target.id){complaints[i]=target;found=1;}
    return found ? writeComplaints() : 0;
}

int deleteComplaint(int id) {
    int i,j=0; loadComplaints();
    for(i=0;i<complaintCount;i++)if(complaints[i].id!=id)complaints[j++]=complaints[i];
    if (j == complaintCount) return 0;
    complaintCount = j;
    return writeComplaints();
}

int saveDepartment(Department d) {
    FILE *f=fopen(DEPARTMENT_FILE,"a"); if(!f)return 0;
    fprintf(f,"%d|%s\n",d.id,d.name); fclose(f); return 1;
}

void loadFeedback(void) {
    FILE *f = fopen(FEEDBACK_FILE, "r");
    char line[1200];
    feedbackCount = 0;
    if (!f) return;
    while (fgets(line, sizeof(line), f) && feedbackCount < MAX_COMPLAINTS) {
        char *fields[4], *p = line;
        int n = 0;
        Feedback item;
        line[strcspn(line, "\r\n")] = '\0';
        fields[n++] = p;
        while (*p && n < 4) {
            if (*p == '|') { *p = '\0'; fields[n++] = p + 1; }
            p++;
        }
        if (n != 4) continue;
        item.complaintId = atoi(fields[0]);
        item.citizenId = atoi(fields[1]);
        item.rating = atoi(fields[2]);
        snprintf(item.comment, sizeof(item.comment), "%s", fields[3]);
        if (item.rating >= 1 && item.rating <= 3) feedbacks[feedbackCount++] = item;
    }
    fclose(f);
}

int feedbackExistsForComplaint(int complaintId) {
    int i;
    loadFeedback();
    for (i = 0; i < feedbackCount; i++)
        if (feedbacks[i].complaintId == complaintId) return 1;
    return 0;
}

int saveFeedback(Feedback item) {
    FILE *f;
    if (feedbackExistsForComplaint(item.complaintId)) return 0;
    if (strchr(item.comment, '|')) return 0;
    f = fopen(FEEDBACK_FILE, "a");
    if (!f) return 0;
    fprintf(f, "%d|%d|%d|%s\n", item.complaintId, item.citizenId, item.rating, item.comment);
    fclose(f);
    return 1;
}
