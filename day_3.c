#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdbool.h>
#include "common.h"

#define NUM_1 7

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

    char r[NUM_1 + 1];
    int rc;
    int i = 0;

    while (1) {
        rc = readline(fd, r, NUM_1 + 1, &offset);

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

    // int n_rect = 0;

    // for (int j = 0; j < NUM_1; j++) {
    //     for (int k = j + 1; k < NUM_1; k++) {
    //         int count = 0;
    //         int first_side[NUM_1] = {0};
    //         int i_first = 0;

    //         for (int m = 0; m < 30; m++) {
    //             if (trees[j][m] == 0) {
    //                 break;
    //             }

    //             for (int n = 0; n < 30; n++) {
    //                 if (trees[k][n] == 0) {
    //                     break;
    //                 }

    //                 printf("%d, %d\n", trees[j][m], trees[k][n]);
    //                 printf("j: %d, m: %d, k: %d, n: %d\n", j, m, k, n);

    //                 if (trees[j][m] != trees[k][n]) {
    //                     if (trees[j][m] <= trees[k][n]) {
    //                         break;
    //                     }
    //                 } else {
    //                     printf("same?\n");
    //                     count++;

    //                     if (count >= 2) {
    //                         for (int p = 0; p < NUM_1; p++) {
    //                             if (first_side[p] == 0) {
    //                                 break;
    //                             }

    //                             if (k - j - 1 == trees[j][m] - first_side[p] - 1) {
    //                                 printf("rect?\n");
    //                                 printf("first side: %d\n", first_side[p]);
    //                                 n_rect++;
    //                                 break;
    //                             }
    //                         }
    //                     }

    //                     first_side[i_first] = trees[j][m];
    //                     i_first++;
    //                     break;
    //                 }
    //             }
    //         }
    //     }
    // }

    // printf("part 1\n");
    // printf("number of rectangles: %d\n", n_rect);
    // 275

    // for (int j = 0; j < NUM_1; j++) {
    //     for (int k = 0; k < 30; k++) {
    //         printf("%d, ", trees[j][k]);
    //     }
    //     printf("\n");
    // }
    //
    // 2, 0, 0,
    // 5, 0, 0,
    // 0, 0, 0,
    // 1, 0, 0,
    // 4, 0, 0,

    int n_rect = 0;
    char visual_rect[NUM_1][NUM_1] ;
    i = 0;

    while (i < NUM_1) {
        int k = 0;
        while (k < NUM_1) {
            visual_rect[i][k] = '.';
            k++;
        }
        i++;
    }

    for (int j = 0; j < NUM_1; j++) {
        int combination[NUM_1 * NUM_1][2] = {0};
        int i_comb = 0;

        for (int k = j + 1; k < NUM_1; k++) {
            int count = 0;

            for (int m = 0; m < 30; m++) {
                if (trees[j][m] == 0) {
                    break;
                }

                for (int n = 0; n < 30; n++) {
                    bool pass = false;

                    if (trees[k][n] == 0) {
                        break;
                    }

                    printf("%d, %d\n", trees[j][m], trees[k][n]);
                    printf("j: %d, m: %d, k: %d, n: %d\n", j, m, k, n);
                    int jump = 0;
                    int jump_col = 0;

                    if (trees[k][n] > trees[j][m]) {
                        jump = j + trees[k][n] - trees[j][m];
                        jump_col = trees[k][n] - (trees[k][n] - trees[j][m]) - (k - j);
                    } else if (trees[k][n] < trees[j][m]) {
                        jump = j + trees[j][m] - trees[k][n];
                        jump_col = trees[j][m] + k - j;
                    } else {
                        // means normal
                        jump = j + trees[k][n] - trees[j][m];
                        jump_col = trees[j][m] + k - j;
                    }

                    if (jump >= NUM_1) {
                        count = 0;
                        continue;
                    }

                    printf("jump: %d\n", jump);
                    printf("jump_col: %d\n", jump_col);

                    for (int p = 0; p < 30; p++) {
                        if (trees[jump][p] == 0) {
                            printf("failed\n");
                            break;
                        }

                        if (trees[jump][p] == jump_col) {
                            printf("corner\n");
                            count++;
                            break;
                        }
                    }

                    if (trees[k][n] != trees[j][m]) {
                        for (int q = 0; q < NUM_1 * NUM_1; q++) {
                            if (combination[q][0] == k && combination[q][1] == trees[k][n]) {
                                pass = true;
                                printf("comb 0: %d, comb 1: %d\n", combination[q][0], combination[q][1]);
                                break;
                            }
                        }
                    }

                    if (pass) {
                        continue;
                    }

                    int jump_2 = jump + k - j;
                    int jump_col_2 = trees[k][n] + (jump_col - trees[j][m]);
                    printf("second jump: %d\n", jump_2);
                    printf("second jump_col: %d\n", jump_col_2);

                    if (jump_2 >= NUM_1) {
                        count = 0;
                        continue;
                    }

                    for (int p = 0; p < 30; p++) {
                        if (trees[jump_2][p] == 0) {
                            printf("failed\n");
                            break;
                        }

                        if (trees[jump_2][p] == jump_col_2) {
                            printf("corner\n");
                            count++;
                            break;
                        }
                    }

                    printf("count: %d\n", count);

                    if (count == 2) {
                        printf("rect?\n");
                        n_rect++;
                        if (trees[k][n] != trees[j][m]) {
                            combination[i_comb][0] = k;
                            combination[i_comb][1] = trees[k][n];
                            i_comb++;
                            combination[i_comb][0] = jump;
                            combination[i_comb][1] = jump_col;
                            i_comb++;
                            combination[i_comb][0] = jump_2;
                            combination[i_comb][1] = jump_col_2;
                            i_comb++;
                        }
                        visual_rect[j][trees[j][m] - 1] = '#';
                        visual_rect[k][trees[k][n] - 1] = '#';
                        visual_rect[k][trees[k][n] - 1] = '#';
                        visual_rect[jump][jump_col - 1] = '#';
                        visual_rect[jump_2][jump_col_2 - 1] = '#';

                        for (int a = 0; a < NUM_1; a++) {
                            for (int b = 0; b < NUM_1; b++) {
                                printf("%c", visual_rect[a][b]);
                            }
                            printf("\n");
                        }
                        i = 0;

                        while (i < NUM_1) {
                            int k = 0;
                            while (k < NUM_1) {
                                visual_rect[i][k] = '.';
                                k++;
                            }
                            i++;
                        }
                        sleep(1);
                    }

                    count = 0;
                }
            }
        }

        // for (int a = 0; a < NUM_1; a++) {
        //     for (int b = 0; b < NUM_1; b++) {
        //         printf("%c", visual_rect[a][b]);
        //     }
        //     printf("\n");
        // }
        // i = 0;

        // while (i < NUM_1) {
        //     int k = 0;
        //     while (k < NUM_1) {
        //         visual_rect[i][k] = '.';
        //         k++;
        //     }
        //     i++;
        // }
        // sleep(2);
    }

    printf("number of rectangles: %d\n", n_rect);
    return 0;
}
