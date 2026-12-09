// include guard
#ifndef __common_h__
#define __common_h__

#include <unistd.h>
ssize_t readline(int fd, char *buf, size_t __nbyte, off_t *offset);

#endif
