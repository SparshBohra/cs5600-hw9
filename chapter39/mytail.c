#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define CHUNK 4096

int main(int argc, char *argv[])
{
    int n, fd, i;
    char *file;
    struct stat st;
    off_t pos, start;
    ssize_t got;
    char buf[CHUNK];
    int found = 0;

    if (argc != 3 || argv[1][0] != '-') {
        fprintf(stderr, "usage: %s -n file\n", argv[0]);
        return 1;
    }
    n = atoi(argv[1] + 1);
    file = argv[2];
    if (n <= 0) {
        fprintf(stderr, "n must be > 0\n");
        return 1;
    }

    fd = open(file, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }
    if (fstat(fd, &st) != 0) {
        perror("fstat");
        close(fd);
        return 1;
    }
    if (st.st_size == 0) {
        close(fd);
        return 0;
    }

    pos = st.st_size;
    while (pos > 0 && found <= n) {
        off_t chunk = pos > CHUNK ? CHUNK : pos;
        pos -= chunk;
        if (lseek(fd, pos, SEEK_SET) < 0) {
            perror("lseek");
            close(fd);
            return 1;
        }
        got = read(fd, buf, (size_t)chunk);
        if (got < 0) {
            perror("read");
            close(fd);
            return 1;
        }
        for (i = (int)got - 1; i >= 0; i--) {
            if (buf[i] == '\n') {
                found++;
                if (found > n) {
                    start = pos + i + 1;
                    goto print;
                }
            }
        }
    }
    start = 0;

print:
    if (lseek(fd, start, SEEK_SET) < 0) {
        perror("lseek");
        close(fd);
        return 1;
    }
    while ((got = read(fd, buf, CHUNK)) > 0)
        write(STDOUT_FILENO, buf, (size_t)got);
    close(fd);
    return 0;
}
