
#include "../Inc/allocation_tracker.h"
#include "../Inc/main.h"
#include <stddef.h>

Allocation *global_array = NULL;
int capacity = 0;
int itemcount = 0; //this will also function as id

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

void remove_allocation(int identifier) {

}

void print_allocation(int identifier) {

}

void init_array(size_t size) {
    global_array = malloc(size * sizeof(Allocation));
    if (global_array == NULL) {
        perror("Failed to allocate memory");
        exit(1);
    }
}