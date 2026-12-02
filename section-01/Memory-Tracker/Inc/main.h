
#ifndef MAIN_H
#define MAIN_H
#include <stddef.h>


/**
 * @note: This struct holds the memory allocation's assigned id, size, and memory address
 */
typedef struct {
    int id;         //unique identifier for this allocation
    size_t size;    //size of this allocation in bytes
    void* addr;     //address in memory returned by malloc
} Allocation;



#endif