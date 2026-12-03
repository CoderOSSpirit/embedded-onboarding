
#include "../Inc/allocation_tracker.h"
#include "../Inc/main.h"
#include <stddef.h>
#include <string.h>

Allocation *global_array = NULL;
int capacity = 0;
int itemcount = 0; //this will also function as id

/**
 * @brief This function tracks memory allocation for the user
 * @note This function will create a struct, add it to a dynamic array, resizing that array if needed, and return an id so it can be looked up later
 * Its address and size are stored in the struct, allowing for memory usage to be easily tracked
 * 
 * @param size_allocation specifies the size of the new memory allocation so allocation can properly be tracked
 * 
 * @retval This returns an assigned id, which is created by starting at zero and incrementing every time a new memory allocation is tracked.
 *          This id is important for removal and lookup later
 */
int add_allocation(size_t size_allocation) {
    Allocation temp;
    temp.size = size_allocation;
    temp.addr = &temp;
    if (itemcount == capacity) {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        Allocation* i = realloc(global_array, capacity * sizeof(Allocation));
        if (i == NULL) {
            printf("Memory allocation failed.\n");
            return;
        }
        global_array = i;
    }
    itemcount++;
    temp.id = itemcount;
    global_array[itemcount] = temp;
    return itemcount;
}

/**
 * @note This frees the array from memory if the user wants to reset it
 */
void delete_array() {
    free(global_array);
}

/**
 * @brief This function takes a unique id, finds the memory allocation in array, and deletes it
 * @note This function removes from the dynamic array by finding the struct based on id
 *       and returns the struct that is deleted as a pointer
 * 
 * @param id is the unique identifier given when the struct is initially added to the array
 * 
 * @retval Returns -1 if no struct found, and 1 if the struct is found
 */
int remove_allocation(int id) {
    int size = sizeof(global_array)/sizeof(global_array[0]);
    for (int i = 0; i < size; i++) {
        Allocation* temp = &global_array[i];
        if (temp -> id == id) {
            memmove(&global_array[i], &global_array[i+1], (size - i - 1) * sizeof(global_array[0]));
            size--;
            itemcount--;
            free(temp);
            return 1;
        }
    }
    return -1;
}

/**
 * @brief This function prints all memory allocations stored in the dynamic array
 * 
 * @note This function takes no parameters and returns nothing: it simply prints out all
 *       the currently stored memory allocations
 */
void print_allocations() {
    int size = sizeof(global_array)/sizeof(global_array[0]);
    for (int i = 0; i < size; i++) {
        Allocation temp = global_array[i];
        printf("Allocation: ");
        printf("%d", i);
        printf(", id: ");
        printf("%d", temp.id);
        printf(", size: ");
        printf("%d", temp.size);
        printf(", memory address: ");
        printf("%d", temp.addr);
        printf("\n");
    }
}

/**
 * @note This creates an initial global array where all the structs will be stored
 */
void init_array(size_t size) {
    global_array = malloc(size * sizeof(Allocation));
    if (global_array == NULL) {
        perror("Failed to allocate memory");
        exit(1);
    }
}