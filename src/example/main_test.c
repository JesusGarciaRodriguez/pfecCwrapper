#include <stdio.h>
#include <Zp.h>

int main() {
    Zp *a = zpFromInt(5);
    Zp *b = zpFromInt(8);
    add( a, b );

    printf( "sum is ");
    print(a);
    printf("\n");
    return 0;
}
