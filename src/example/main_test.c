#include <stdio.h>
#include <Zp.h>
#include <g1.h>
#include <g2.h>
#include <g3.h>
#include <pair.h>
#include <time.h>

static inline G1* pedersencommit(G1* res, G1* aux, G1* g, G1* h, Zp* x, Zp* z){
    g1CopyValue(res,g);
    g1CopyValue(aux,h);
    g1Mul(res,x);
    g1Mul(aux,z);
    g1Add(res,aux);
    return res;
}

long pedersenBenchmark(int n, ranGen * rng){
    Zp *aux=zpRandom(rng);
    Zp *aux2=zpRandom(rng);
    G1 *g=g1Generator();
    G1 *h=g1Generator();
    g1Mul(g,aux);
    zpRandomValue(rng,aux);
    g1Mul(g,aux);
    clock_t start_time = clock();
    G1 *aux1g=g1Copy(g);
    G1 *aux2h=g1Copy(h);
    for(int i=0;i<n;i++){
        clock_t start_time1=clock();
        pedersencommit(aux1g,aux2h,g,h,aux,aux2);
        //printf("i:%d, %lf\n",i,(double)(clock() - start_time1) / CLOCKS_PER_SEC);
    }
    g1Free(g);
    g1Free(h);
    g1Free(aux1g);
    g1Free(aux2h);
    zpFree(aux);
    zpFree(aux2);
    return (long) clock()-start_time;
}

int main() {
    char bytes[]="RandomBytes";
    ranGen *rng=rgInit(bytes,sizeof(bytes)/sizeof(bytes[0]));
    int n=10000;
    printf("Done in %f milliseconds\n",(double) pedersenBenchmark(n,rng)/ CLOCKS_PER_SEC);
    rgFree(rng);
    return 0;
}
