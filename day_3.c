#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdbool.h>
#include "common.h"

#define NUM_1 141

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

    int trees[NUM_1][30] = {0};
    off_t offset = 0;

    char r[142];
    int rc;
    int i = 0;

    while (1) {
        rc = readline(fd, r, 142, &offset);

        if (rc == 0) {
            break;
        }

        if (rc < 0) {
            fprintf(stderr, "error: something wrong with read\n");
            exit(1);
        }

        int k = 0;

        for (int j = 0; j < NUM_1; j++) {
            if (r[j] == '#') {
                trees[i][k] = j + 1;
                k++;
            }
        }

        i++;
    }

    close(fd);

    // for (int j = 0; j < NUM_1; j++) {
    //     for (int k = 0; k < 30; k++) {
    //         printf("%d, ", trees[j][k]);
    //     }
    //     printf("\n");
    // }
    //
    // 1, 3, 5
    // 0, 0, 0
    // 1, 3, 5
    // 0, 0, 0
    // 1, 3, 5

    int n_rect = 0;

    for (int j = 0; j < NUM_1; j++) {
        for (int k = j + 1; k < NUM_1; k++) {
            int count = 0;
            int first_side[NUM_1] = {0};
            int i_first = 0;

            for (int m = 0; m < 30; m++) {
                if (trees[j][m] == 0) {
                    break;
                }

                for (int n = 0; n < 30; n++) {
                    if (trees[k][n] == 0) {
                        break;
                    }

                    printf("%d, %d\n", trees[j][m], trees[k][n]);
                    printf("j: %d, m: %d, k: %d, n: %d\n", j, m, k, n);

                    if (trees[j][m] != trees[k][n]) {
                        if (trees[j][m] <= trees[k][n]) {
                            break;
                        }
                    } else {
                        printf("same?\n");
                        count++;

                        if (count >= 2) {
                            for (int p = 0; p < NUM_1; p++) {
                                if (first_side[p] == 0) {
                                    break;
                                }

                                if (k - j - 1 == trees[j][m] - first_side[p] - 1) {
                                    printf("rect?\n");
                                    printf("first side: %d\n", first_side[p]);
                                    n_rect++;
                                    break;
                                }
                            }
                        }

                        first_side[i_first] = trees[j][m];
                        i_first++;
                        break;
                    }
                }
            }
        }
    }

    printf("number of rectangles: %d\n", n_rect);
    return 0;
}
