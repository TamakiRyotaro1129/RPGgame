#include <stdio.h>

int main(void)
{
    int a;
    int b[3];
    int c[3][3];

    for(int i = 0; i < 3; i++) {
        b[i] = 1;
    }

    printf("%d  %d   %d\n", sizeof(a), sizeof(b), sizeof(c));

    return 0;
}
