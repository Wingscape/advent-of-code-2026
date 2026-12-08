#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include "hashmap.h"

void
usage(char *prog) {
    fprintf(stderr, "usage: %s i for input filename\n", prog);
    exit(1);
}

int
compare(const void *a, const void *b) {
    char x = *(const char *)a;
    char y = *(const char *)b;
    node_t *buckets[BASE_MOD] = {NULL};

    h_put(buckets, 'r', 0);
    h_put(buckets, 'v', 1);
    h_put(buckets, 'b', 2);
    h_put(buckets, 'g', 3);
    h_put(buckets, 'y', 4);
    h_put(buckets, 'o', 5);
    h_put(buckets, '\0', 6);

    if (h_get(buckets, x) < h_get(buckets, y)) {
        return -1;
    }

    if (h_get(buckets, x) > h_get(buckets, y)) {
        return 1;
    }

    return 0;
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

    char r[1003];
    int rc = read(fd, r, 1003);
    r[1002] = '\0';
    close(fd);

    if (rc < 0) {
        fprintf(stderr, "error: something wrong with read\n");
        exit(1);
    }

    char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int distance = 0;
    int i = 1;
    int j = 0;

    while (1) {
        // end of line
        if (r[j] == '\0') {
            break;
        }

        if (waypoints[i] == r[j]) {
            j++;
        }

        printf("%c", r[j]);
        distance++;
        i++;

        if (i == 6) {
            i = 0;
        }
    }

    printf("\n");
    printf("part 1\n");
    printf("distance: %d\n", distance);

    qsort(r, 1003, sizeof(r[0]), compare);
    distance = 0;
    i = 1;
    j = 0;

    while (1) {
        // end of line
        if (r[j] == '\0') {
            break;
        }

        if (waypoints[i] == r[j]) {
            j++;
        }

        printf("%c", r[j]);
        distance++;
        i++;

        if (i == 6) {
            i = 0;
        }
    }

    printf("\n");
    printf("part 2\n");
    printf("distance: %d\n", distance);

    return 0;
}
