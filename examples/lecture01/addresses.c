#include <stdio.h>
#include <stdlib.h>
int global_var;      /* глобальная (статическая) переменная */
int global_var_initialized = 42;

int main(void) {
    int local_var = 10;   /* локальная переменная (стек) */
    int *ptr = &local_var; /* указатель на локальную переменную */

    int *alloc = (int *)malloc(sizeof(int));

    printf("global_var: value = %d, address = %p\n", global_var, (void *)&global_var);
    printf("local_var : value = %d, address = %p\n", local_var,  (void *)&local_var);
    printf("ptr       : value (address of local_var) = %p, own address = %p\n",
           (void *)ptr, (void *)&ptr);
    printf("*ptr      : value at address stored in ptr = %d\n", *ptr);
    printf("alloc     : address = %p\n", (void *)alloc);

    free(alloc);

    return 0;
}

