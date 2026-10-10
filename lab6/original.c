/* LAB6 variant 4, digit 0. Deliberately vulnerable, local container only.
   The exercise's gets is declared explicitly for modern compiler headers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
extern char *gets(char *);

void checkArg(char *a) {
    while (*a) {
        switch (*a) {
        case ';': case '&': case '|': case ',': case '$': case '(':
        case ')': case '{': case '}': case '`': case '>': case '<':
            puts("Forbidden character"); exit(1);
        }
        a++;
    }
}

int main(void) {
    char *arg = malloc(0x20);
    char *cmd = malloc(0x400);
    setreuid(geteuid(), geteuid());
    strcpy(cmd, "/bin/ls -l ");
    gets(arg);
    checkArg(arg);
    strcat(cmd, arg);
    system(cmd);
    return 0;
}
