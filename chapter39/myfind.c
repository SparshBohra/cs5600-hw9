#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void walk(const char *dir)
{
    DIR *d;
    struct dirent *ent;
    char path[1024];
    struct stat st;

    d = opendir(dir);
    if (d == NULL) {
        perror(dir);
        return;
    }

    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;
        snprintf(path, sizeof(path), "%s/%s", dir, ent->d_name);
        printf("%s\n", path);
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode))
            walk(path);
    }
    closedir(d);
}

int main(int argc, char *argv[])
{
    char cwd[1024];
    char *root;

    if (argc > 2) {
        fprintf(stderr, "usage: %s [dir]\n", argv[0]);
        return 1;
    }
    if (argc == 2) {
        root = argv[1];
    } else {
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            return 1;
        }
        root = cwd;
    }
    printf("%s\n", root);
    walk(root);
    return 0;
}
