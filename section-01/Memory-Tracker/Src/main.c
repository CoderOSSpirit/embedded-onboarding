#include "../Inc/main.h"
#include <stdio.h>
#include "../Inc/allocation_tracker.h"

int main(void) {
    size_t arr_size = 1;
    init_array(arr_size);
    size_t size = 20;
    int one = add_allocation(size);
    size = 15;
    int two = add_allocation(size);
    size = 35;
    int three = add_allocation(size);
    print_allocations();
    remove_allocation(two);
    print_allocations();
    remove_allocation(one);
    remove_allocation(three);
    delete_array();
    return 0;
}
