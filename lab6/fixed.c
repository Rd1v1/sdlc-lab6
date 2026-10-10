/* Bounded input; no shell, no privilege change, fixed executable and --. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    char arg[32];
    if (!fgets(arg, sizeof arg, stdin)) {
        fputs("Missing input\n", stderr); return 2;
    }
    size_t len = strcspn(arg, "\n");
    if (arg[len] != '\n') {
        int next = getchar();
        if (next != '\n' && next != EOF) {
            fputs("Input too long\n", stderr); return 2;
        }
    }
    arg[len] = '\0';
    if (!len) { fputs("Empty path\n", stderr); return 2; }
    execl("/bin/ls", "ls", "-l", "--", arg, (char *)NULL);
    perror("exec");
    return 1;
}
