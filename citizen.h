#ifndef CITIZEN_H
#define CITIZEN_H
#include "common.h"
void citizenRegister(void); void citizenForgotPassword(void); int citizenLogin(Citizen *loggedIn); void viewProfile(Citizen c); void citizenMenu(Citizen c);
#endif
