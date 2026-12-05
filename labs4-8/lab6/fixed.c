#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <stdio.h>

static int read_path(char *buffer, size_t size)
{
    size_t used = 0;
    int byte;
    while ((byte = getchar()) != EOF && byte != '\n') {
        if (byte == '\0' || used == size - 1) {
            fputs("Invalid or oversized path.\n", stderr);
            return 0;
        }
        buffer[used++] = (char) byte;
    }
    if (ferror(stdin) || used == 0) {
        fputs("Expected a directory path.\n", stderr);
        return 0;
    }
    buffer[used] = '\0';
    return 1;
}

static int list_directory(void)
{
    char path[4096];
    if (!read_path(path, sizeof path)) {
        return 1;
    }
    DIR *directory = opendir(path);
    if (directory == NULL) {
        perror("opendir");
        return 1;
    }

    struct dirent *entry;
    int read_error;
    do {
        errno = 0;
        entry = readdir(directory);
        read_error = errno;
        if (entry != NULL && entry->d_name[0] != '.') {
            puts(entry->d_name);
        }
    } while (entry != NULL);
    int close_error = closedir(directory);
    if (read_error != 0 || close_error != 0) {
        fputs("Directory listing failed.\n", stderr);
        return 1;
    }
    return 0;
}

int main(void)
{
    return list_directory();
}
