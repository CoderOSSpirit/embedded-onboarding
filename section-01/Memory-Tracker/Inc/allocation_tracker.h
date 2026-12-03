
#ifndef ALLOCATION_TRACKER_H
#define ALLOCATION_TRACKER_H
#include <stddef.h>

/**
 * @brief function to add memory allocation
 * @note This function will allocate memory based on size requested, add metadata
 * to a dynamic array, and return a unique identifier for the allocation
 */
int add_allocation(size_t size_allocation);

/**
 * @brief function to remove memory allocation and metadata from array 
 * based on the unique identifier given when allocation was created
 */
Allocation* remove_allocation(int id);


/**
 * @brief Function to list all active allocations, their address, and their size
 */
void print_allocations ();

/**
 * @brief Function frees dynamically allocated array from memory
 */
void delete_array();

/**
 * @brief Function initializes array with the requested size from the user
 */
void init_array(size_t size);

#endif