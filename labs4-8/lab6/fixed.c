#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>

static int read_path(char *buffer, size_t size)
{
    size_t used = 0;
    int byte;
    while ((byte = getchar()) != EOF && byte != '\n') {
        if (byte == '\r') {
            if (getchar() == '\n') {
                break;
            }
            fputs("Invalid line ending.\n", stderr);
            return 0;
        }
        if (byte == '\0' || used == size - 1) {
            fputs("Invalid or oversized path.\n", stderr);
            return 0;
        }
        buffer[used++] = (char) byte;
    }
    if (ferror(stdin) || used == 0) {
        fputs("Expected a path.\n", stderr);
        return 0;
    }
    buffer[used] = '\0';
    return 1;
}

/* Metadata for the directory entry itself, including a symlink's own size. */
static int show_entry(int parent, const char *name)
{
    struct stat info;
    if (fstatat(parent, name, &info, AT_SYMLINK_NOFOLLOW) != 0) {
        perror("fstatat");
        return 1;
    }

    struct tm utc;
    char modified[21];
    if (gmtime_r(&info.st_mtime, &utc) == NULL ||
        strftime(modified, sizeof modified, "%Y-%m-%dT%H:%M:%SZ", &utc) == 0) {
        fputs("Cannot format modification time.\n", stderr);
        return 1;
    }

    char type = '?';
    if (S_ISREG(info.st_mode)) {
        type = '-';
    } else if (S_ISDIR(info.st_mode)) {
        type = 'd';
    } else if (S_ISLNK(info.st_mode)) {
        type = 'l';
    }

    return printf("%c %04o %ju %ju %ju %jd %s %s\n", type,
                  (unsigned)(info.st_mode & 07777), (uintmax_t)info.st_nlink,
                  (uintmax_t)info.st_uid, (uintmax_t)info.st_gid,
                  (intmax_t)info.st_size, modified, name) < 0;
}

static int list_directory(const char *path)
{
    DIR *directory = opendir(path);
    if (directory == NULL) {
        if (errno == ENOTDIR) {
            return show_entry(AT_FDCWD, path);
        }
        perror("opendir");
        return 1;
    }

    int status = 0;
    struct dirent *entry;
    int read_error;
    do {
        errno = 0;
        entry = readdir(directory);
        read_error = errno;
        if (entry != NULL && entry->d_name[0] != '.') {
            if (show_entry(dirfd(directory), entry->d_name) != 0) {
                status = 1;
            }
        }
    } while (entry != NULL);
    int close_error = closedir(directory);
    if (read_error != 0 || close_error != 0) {
        fputs("Directory listing failed.\n", stderr);
        return 1;
    }
    return status;
}

int main(void)
{
    char path[4096];
    if (!read_path(path, sizeof path)) {
        return 1;
    }
    int status = list_directory(path);
    if (fflush(stdout) != 0) {
        perror("fflush");
        return 1;
    }
    return status;
}
