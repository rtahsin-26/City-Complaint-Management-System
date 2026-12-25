CITY COMPLAINT MANAGEMENT SYSTEM - C VERSION (WITH SMART AI ASSISTANT)

Files:
main.c, common.c/common.h, data.c/data.h, citizen.c/citizen.h, complaint.c/complaint.h, admin.c/admin.h, department.c/department.h, ai_assistant.c/ai_assistant.h

Main Menu option order:
1. Citizen registration
2. Citizen login
3. Forgot password
4. Public complaint interface
5. Admin login
6. Department staff portal
7. Ask AI Assistant
0. Exit

Compile from project root (PowerShell / MinGW / Terminal):
gcc -std=c99 -Wall -Wextra main.c common.c data.c citizen.c complaint.c admin.c department.c ai_assistant.c -o city_complaint.exe

Run (Windows PowerShell/CMD):
.\city_complaint.exe

Run (Linux / Mac / Git Bash):
./city_complaint.exe

Admin phone: 01700000000
Admin password: admin123
OTP is displayed as a demo; no SMS is sent.

AI Assistant Features:
- Starts conversation with: "AI: Hello!! How can I help you?"
- Accessible from Main Menu, Citizen Menu, Admin Portal, and Department Staff Portal.
- Guides citizens on how to register, log in, submit a complaint, check status, and reset a forgotten password.
- Answers Admin & Department Staff queries using live data (area-wise complaint count, highest complaint area, solved/pending stats).
