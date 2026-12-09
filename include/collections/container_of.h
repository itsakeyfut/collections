#ifndef COLLECTIONS_CONTAINER_OF_H
#define COLLECTIONS_CONTAINER_OF_H

#include <stddef.h>

#define container_of(ptr, type, member)                                                            \
    ((type *)((unsigned char *)(1 ? (ptr) : &((type *)nullptr)->member) - offsetof(type, member)))

#endif