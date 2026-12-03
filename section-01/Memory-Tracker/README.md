# Memory Allocation

This project provides a simple program to easily track memory allocation in C

## Build and Run
Running this is fairly simple. Just load up main, or wherever you need to track your memory, and call:

`add_allocation(size_t size)`

where you pass in the size of your allocation. This will add it to a dynamically allocated array, and will return a unique id so you can find it later.

If you want to remove an allocation, call:

`remove_allocation(int id)`

This will free up the address of the allocation and remove it from the array.

If you want to see all current allocations, run:

`print_allocations() `

## Directory Structure
```
|── Inc
  |  |── allocation_tracker.h
  |  |── main.h
  |── Makefile
  |── README.md
  |── Src
  |  |── allocation_tracker.c
  |  |── main.c
