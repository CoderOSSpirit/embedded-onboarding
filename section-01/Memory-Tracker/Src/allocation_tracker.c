#include "../Inc/allocation_tracker.h"
#include "../Inc/main.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static Allocation *global_array;
static size_t capacity;
static size_t itemcount;
static int next_id = 1;

/**
 * @brief Function to add a new allocation to the array to be tracked
 * @note This function reallocates the array to include more capacity if needed and returns -1 if it failed
 * 
 * @param This takes a parameter of size_t of how much memory the new object will take up
 * 
 * @retval This returns -1 if the method fails and the id number if the allocation is successful
 *
 */
int add_allocation(size_t size_allocation) {

    if (itemcount == capacity) {
        size_t new_capacity = capacity == 0 ? 2 : capacity * 2;
        if (new_capacity < capacity ||
            new_capacity > (size_t)-1 / sizeof(*global_array)) {
            fprintf(stderr, "Allocation tracker capacity overflow.\n");
            return -1;
        }

        Allocation *new_array = realloc(global_array, new_capacity * sizeof(*global_array));
        if (new_array == NULL) {
            perror("Unable to grow allocation tracker");
            return -1;
        }
        global_array = new_array;
        capacity = new_capacity;
    }

    void *address = size_allocation == 0 ? NULL : malloc(size_allocation);
    if (size_allocation != 0 && address == NULL) {
        perror("Unable to allocate tracked memory");
        return -1;
    }

    int id = next_id++;
    global_array[itemcount].id = id;
    global_array[itemcount].size = size_allocation;
    global_array[itemcount].addr = address;
    itemcount++;
    return id;
}

/**
 * @brief This deletes the array by freeing up the address pointer within the struct and then freeing up the memory that the array
 *        itself takes
 */
void delete_array(void) {
    for (size_t i = 0; i < itemcount; i++) {
        free(global_array[i].addr);
    }
    free(global_array);
    global_array = NULL;
    capacity = 0;
    itemcount = 0;
    next_id = 1;
}

/**
 * @brief This removes a memory allocation by finding it with the id passed in from the user
 * 
 * @param This is an integer which is the id assigned when the struct is first added to the array and is passed back to the user
 * 
 * @retval This returns 1 if the function runs successfully, and -1 if it is unsuccessful
 */

int remove_allocation(int id) {
    for (size_t i = 0; i < itemcount; i++) {
        if (global_array[i].id == id) {
            free(global_array[i].addr);
            for (size_t j = i + 1; j < itemcount; j++) {
                global_array[j - 1] = global_array[j];
            }
            itemcount--;
            return 1;
        }
    }
    return -1;
}

/**
 * @brief This prints out all the current memory allocations
 */
void print_allocations(void) {
    for (size_t i = 0; i < itemcount; i++) {
        printf("Allocation: %zu, id: %d, size: %zu, memory address: %p\n",
               i, global_array[i].id, global_array[i].size,
               global_array[i].addr);
    }
}

/**
 * @brief This initializes the array so it can be created as a global variable
 * @note This function must be called in main to work correctly
 * 
 * @param User can specify the initial size of the array that they want
 */
void init_array(size_t size) {
    delete_array();
    if (size == 0) {
        return;
    }
    if (size > (size_t)-1 / sizeof(*global_array)) {
        fprintf(stderr, "Allocation tracker capacity overflow.\n");
        exit(EXIT_FAILURE);
    }

    global_array = malloc(size * sizeof(*global_array));
    if (global_array == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    capacity = size;
}
