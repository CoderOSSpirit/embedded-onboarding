
#ifndef MAIN_H
#define MAIN_H
#include <stddef.h>


/**
 * @note: This struct holds the memory allocation's assigned id, size, and memory address
 */
typedef struct {
    int id;
    size_t size;
    void* addr;
} allocation_t;



#endif