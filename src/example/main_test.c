#include <stdio.h>
#include <Zp.h>
#include <g1.h>

int main() {
    Zp *a = zpFromInt(5);
    Zp *b = zpFromInt(8);
    zpAdd(a,b);

    printf( "sum is ");
    zpPrint(a);
    printf("\n");
    zpFree(a);
    zpFree(b);
    G1 *g=g1Generator();
    g1Print(g);
    g1Free(g);
    return 0;
}
