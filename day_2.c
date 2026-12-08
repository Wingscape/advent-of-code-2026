#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>

void
usage(char *prog) {
    fprintf(stderr, "usage: %s i for input filename\n", prog);
    exit(1);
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

    printf("distance: %d\n", distance);
    return 0;
}
