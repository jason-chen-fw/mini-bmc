#include <stdio.h>

int main(void) {
    int a = 10, b = 20;

    const int *p = &a;
    //*p = 30;
    p = &b;

    int *const q = &a;
    *q = 30;
    //q = &b;

    printf("*p = %d, *q = %d, a = %d\n", *p, *q, a);
    return 0;
}
