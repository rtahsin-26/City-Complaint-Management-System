#include "common.h"
void readLine(const char *prompt, char *out, int size) {
    int ch;
    printf("%s", prompt);
    if (fgets(out, size, stdin) == NULL) { out[0]='\0'; return; }
    if (strchr(out, '\n') == NULL) while ((ch=getchar())!='\n' && ch!=EOF) {}
    out[strcspn(out, "\n")] = '\0';
}

int readInt(const char *prompt) {
    char line[80], extra;
    int n;
    while (1) {
        readLine(prompt,line,sizeof(line));
        if (sscanf(line,"%d %c",&n,&extra)==1) return n;
        puts("Please enter a valid number.");
    }
}

void pauseScreen(void) { char x[8]; readLine("\nPress ENTER to continue...",x,sizeof(x)); }

void lowerText(char *s) { int i; for(i=0;s[i];i++) s[i]=(char)tolower((unsigned char)s[i]); }

int sameText(const char *a,const char *b) {
    char x[SIZE],y[SIZE];
    snprintf(x,sizeof(x),"%s",a); snprintf(y,sizeof(y),"%s",b);
    lowerText(x); lowerText(y); return strcmp(x,y)==0;
}
