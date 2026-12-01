#include <stdio.h>
#include <stdlib.h>

void FizzBuzz(int n);
int descendingOrder(const void *a, const void *b);


int main(int argc, char *argv[]) {
    int n = 20;
    int *arr = malloc(n * sizeof(int));
     if (arr == NULL) {
        printf("Memory allocation failed!\n");
        free(arr);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;
        //FizzBuzz(arr[i]);
        //printf("%d\n", i);
    }
    for (int j = 0; j < 30; j++) {
        //FizzBuzz(j);
       // printf("%d\n", j);
    }
    size_t n_arr = sizeof(arr)/sizeof(arr[0]);
    qsort(arr, n, sizeof(int), descendingOrder);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]); // Output: 4 8 15 23 42
    }
    free(arr);
    return 0;
}

void FizzBuzz(int n) {
    if (n % 3 == 0 && n % 5 == 0) {
        printf("FizzBuzz\n");
    } else if (n % 3 == 0) {
        printf("Fizz\n");
    } else if (n % 5 == 0) {
        printf("Buzz\n");
    }
}

int descendingOrder(const void *a, const void *b) {
    int val_a = *(const int *)a;
    int val_b = *(const int *)b;
    if (val_a < val_b) {
        return 1;
    }
    if (val_a > val_b) {
        return -1;
    }
    return 0;
}