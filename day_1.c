#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <limits.h>
#include "hashmap.h"

void
usage(char *prog) {
    fprintf(stderr, "usage: %s i for input filename\n", prog);
    exit(1);
}

int
compare(const void *a, const void *b) {
    const int *x = (const int *)a;
    const int *y = (const int *)b;

    if (x[1] < y[1]) {
        return -1;
    }

    if (x[1] > y[1]) {
        return 1;
    }

    return 0;
}

// On a 64-bit system, read() returns a 64-bit ssize_t.
// Stuffing it into a 32-bit int truncates the upper bits.
// A successful read of, say, 4,294,967,297 bytes would be stored as 1.
// A wrong value, no error, no crash.
// That is why we use ssize_t(POSIX type).
ssize_t
readline(int fd, char *buf, size_t __nbyte, off_t *offset) {
    ssize_t nch = 0;

    // reposition offset every call
    if ((nch = lseek(fd, *offset, SEEK_SET)) != -1) {
        // use read and modify the buff
        nch = read(fd, buf, __nbyte);
    }

    if (nch == -1) {
        fprintf(stderr, "error: lseek or read doesn't work lol\n");
        return nch;
    }

    if (nch == 0) return 0;
    ssize_t ix = 0;
    char *p = buf;

    // searching for '\n' and replace it with '\0'
    // p++ is just move pointer
    while (ix < nch && *p != '\n') p++, ix++;
    *p = 0;

    // means newline not found
    if (ix == nch) {
        *offset += nch;
        return nch < (ssize_t)__nbyte ? nch : 0;
    }

    // set the offset where '\n' belong
    *offset += ix + 1;
    return ix;
}

int
main(int argc, char *argv[]) {
    int ch;
    char *in_file = "";

    while ((ch = getopt(argc, argv, "i:")) != -1) {
        switch (ch) {
            case 'i':
                in_file = strdup(optarg);
                break;
            default:
                usage(argv[0]);
        }
    }

    int fd = open(in_file, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "error: fd not working\n");
        exit(1);
    }

    node_t *buckets[BASE_MOD] = {NULL};
    off_t offset = 0;
    char r[10];
    int rc;

    while (1) {
        rc = readline(fd, r, 10, &offset);

        if (rc == 0) {
            break;
        }

        if (rc < 0) {
            fprintf(stderr, "error: something wrong with read\n");
            exit(1);
        }

        char *invalid;
        long val = strtol(r, &invalid, 10);

        if (invalid == r) {
            printf("no digits\n");
        } else {
            h_put(
                buckets,
                (int)val,
                h_get(buckets, (int)val) + 1
            );
        }
    }

    int a, b, c;
    a = b = c = 0;

    int key_a, key_b, key_c;
    key_a = key_b = key_c = 0;

    for (int i = 0; i < BASE_MOD; i++) {
        if (buckets[i] != NULL) {
            int num = h_get(buckets, i);

            if (a < num) {
                a = num;
                key_a = i;
            } else if (b < num) {
                b = num;
                key_b = i;
            } else if (c < num) {
                c = num;
                key_c = i;
            } else {
                continue;
            }
        }
    }

    printf("a: %d, b: %d, c: %d\n", a, b, c);
    printf("key_a: %d, key_b: %d, key_c: %d\n", key_a, key_b, key_c);
    printf("result for part 1: %d\n", (key_a * key_b * key_c));

    int temp[BASE_MOD][2] = {0};

    for (int i = 0; i < BASE_MOD; i++) {
        if (buckets[i] != NULL) {
            temp[i][0] = i;
            temp[i][1] = h_get(buckets, i);
        }
    }

    qsort(temp, BASE_MOD, sizeof(temp[0]), compare);

    a = b = c = INT_MAX;
    key_a = key_b = key_c = 0;

    for (int i = 0; i < BASE_MOD; i++) {
        if (temp[i] != NULL) {
            int num = temp[i][1];

            if (num == 0) {
                continue;
            }

            if (a > num) {
                a = num;
                key_a = temp[i][0];
            } else if (b > num) {
                b = num;
                key_b = temp[i][0];
            } else if (c > num) {
                c = num;
                key_c = temp[i][0];
            } else {
                continue;
            }
        }
    }

    printf("a: %d, b: %d, c: %d\n", a, b, c);
    printf("key_a: %d, key_b: %d, key_c: %d\n", key_a, key_b, key_c);
    printf("result for part 2: %d\n", (key_a * key_b * key_c));

    h_free(buckets);
    close(fd);
    return 0;
}
