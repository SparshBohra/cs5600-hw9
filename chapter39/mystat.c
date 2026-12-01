#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    struct stat st;
    char *path;

    if (argc != 2) {
        fprintf(stderr, "usage: %s path\n", argv[0]);
        return 1;
    }
    path = argv[1];

    if (stat(path, &st) != 0) {
        perror("stat");
        return 1;
    }

    printf("  File: %s\n", path);
    printf("  Size: %lld\n", (long long)st.st_size);
    printf("Blocks: %lld\n", (long long)st.st_blocks);
    printf(" Inode: %llu\n", (unsigned long long)st.st_ino);
    printf(" Links: %d\n", (int)st.st_nlink);
    printf("  Mode: %o\n", (unsigned)st.st_mode);
    printf("   UID: %d\n", (int)st.st_uid);
    printf("   GID: %d\n", (int)st.st_gid);
    if (S_ISREG(st.st_mode))
        printf("  Type: regular file\n");
    else if (S_ISDIR(st.st_mode))
        printf("  Type: directory\n");
    else
        printf("  Type: other\n");
    return 0;
}
