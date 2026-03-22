#include <stdio.h>

int main(void) {
    int array[5] = {10, 20, 30, 40, 50};
    int *p = array; /* эквивалентно &array[0] */

    printf("array base address: %p\n", (void *)array);
    printf("p (=&array[0])    : %p, *p = %d\n", (void *)p, *p);

    /* Сдвижение указателя на 1 элемент (int) вперёд */
    p = p + 1;
    printf("p + 1             : %p, *p = %d\n", (void *)p, *p);

    /* Разница указателей показывает число элементов между ними */
    int *p_start = &array[0];
    int *p_end = &array[4];
    printf("p_start           : %p, p_end = %p\n", (void *)p_start, (void *)p_end);
    printf("p_end - p_start   : %td (number of int elements between)\n", p_end - p_start);

    /* Небезопасный доступ за пределы массива (делать так не нужно, только для демонстрации) */
    int *out_of_bounds = &array[5]; /* формально за границей массива */
    printf("out_of_bounds ptr : %p (do NOT dereference in real code)\n", (void *)out_of_bounds);

    return 0;
}
