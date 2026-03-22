#include <stdio.h>
#include <stdlib.h>

int global_var = 100;           /* глобальная переменная (статическая область) */

void demo_function(void) {
    static int static_local = 200; /* статическая локальная (тоже статическая область) */
    int local_var = 300;           /* локальная переменная (стек) */
    int *heap_var = malloc(sizeof(int)); /* динамическая переменная (куча) */

    if (heap_var == NULL) {
        perror("malloc");
        return;
    }
    *heap_var = 400;

    printf("global_var   : value = %d, address = %p\n", global_var, (void *)&global_var);
    printf("static_local : value = %d, address = %p\n", static_local, (void *)&static_local);
    printf("local_var    : value = %d, address = %p\n", local_var, (void *)&local_var);
    printf("heap_var     : value = %d, address (pointer itself) = %p, pointed-to address = %p\n",
           *heap_var, (void *)&heap_var, (void *)heap_var);

    free(heap_var);
}

int main(void) {
    printf("=== First call ===\n");
    demo_function();

    printf("\n=== Second call (note static_local) ===\n");
    demo_function();

    return 0;
}

