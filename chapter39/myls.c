#include <dirent.h>
#include <errno.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void print_mode(mode_t m)
{
    char s[11];
    s[0] = S_ISDIR(m) ? 'd' : S_ISREG(m) ? '-' : '?';
    s[1] = (m & S_IRUSR) ? 'r' : '-';
    s[2] = (m & S_IWUSR) ? 'w' : '-';
    s[3] = (m & S_IXUSR) ? 'x' : '-';
    s[4] = (m & S_IRGRP) ? 'r' : '-';
    s[5] = (m & S_IWGRP) ? 'w' : '-';
    s[6] = (m & S_IXGRP) ? 'x' : '-';
    s[7] = (m & S_IROTH) ? 'r' : '-';
    s[8] = (m & S_IWOTH) ? 'w' : '-';
    s[9] = (m & S_IXOTH) ? 'x' : '-';
    s[10] = '\0';
    printf("%s", s);
}

static void list_one(const char *dir, const char *name, int longfmt)
{
    char path[1024];
    struct stat st;
    struct passwd *pw;
    struct group *gr;

    if (!longfmt) {
        printf("%s\n", name);
        return;
    }

    snprintf(path, sizeof(path), "%s/%s", dir, name);
    if (lstat(path, &st) != 0) {
        perror(path);
        return;
    }
    print_mode(st.st_mode);
    printf(" %2d", (int)st.st_nlink);
    pw = getpwuid(st.st_uid);
    gr = getgrgid(st.st_gid);
    printf(" %s %s", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");
    printf(" %8lld %s\n", (long long)st.st_size, name);
}

int main(int argc, char *argv[])
{
    int longfmt = 0;
    char *dir = NULL;
    char cwd[1024];
    DIR *d;
    struct dirent *ent;
    int i;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0)
            longfmt = 1;
        else
            dir = argv[i];
    }
    if (dir == NULL) {
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            return 1;
        }
        dir = cwd;
    }

    d = opendir(dir);
    if (d == NULL) {
        perror(dir);
        return 1;
    }
    while ((ent = readdir(d)) != NULL)
        list_one(dir, ent->d_name, longfmt);
    closedir(d);
    return 0;
}
