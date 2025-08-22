#ifndef SLICE_H_
#define SLICE_H_

#include <stddef.h>

struct slice {
    char *buf;
    size_t start, len;
};

#endif
