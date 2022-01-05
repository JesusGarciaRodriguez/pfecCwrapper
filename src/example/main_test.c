#include <stdio.h>
#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>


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
    G2 *g2=g2Generator();
    g2Print(g2);
    G3 *g3=pair(g,g2);    
    g3Print(g3);

    g1Free(g);
    g2Free(g2);
    g3Free(g3);
    return 0;
}
