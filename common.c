#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "common.h"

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
