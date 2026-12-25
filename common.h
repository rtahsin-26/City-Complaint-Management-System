#ifndef COMMON_H
#define COMMON_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#define MAX_CITIZENS 500
#define MAX_COMPLAINTS 1000
#define MAX_DEPARTMENTS 100
#define SIZE 256
typedef struct { int id; char name[SIZE], phone[SIZE], email[SIZE], password[SIZE]; } Citizen;
typedef struct { int id, citizenId, verified; char category[SIZE], title[SIZE], location[SIZE], description[SIZE], department[SIZE], status[SIZE]; } Complaint;
typedef struct { int id; char name[SIZE]; } Department;
typedef struct { int complaintId, citizenId, rating; char comment[SIZE]; } Feedback;
void readLine(const char *prompt,char *out,int size); int readInt(const char *prompt); void pauseScreen(void); void lowerText(char *s); int sameText(const char *a,const char *b);
#endif
