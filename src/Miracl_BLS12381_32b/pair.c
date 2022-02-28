#include <pair.h>
#include "types.h"
#include <../lib/Miracl_BLS12381_32b/pair_BLS12381.h>


G3* pair(const G1 *a,const G2 *b){
    G3* result=malloc(sizeof(G3));
    result->z=malloc(sizeof(FP12_BLS12381));
    PAIR_BLS12381_ate(result->z,b->p,a->p);
    return result;
}


G3* multipair(const G1 *a[], const G2 *b[], int n){
    //Error handling: Check array sizes
    FP12_BLS12381 r[n];
    PAIR_BLS12381_initmp(r);
    for(int i=0;i<n;i++){
        PAIR_BLS12381_another(r,b[i]->p,a[i]->p);
    }
    FP12_BLS12381 *res=malloc(sizeof(FP12_BLS12381));
    PAIR_BLS12381_miller(res,r);
    PAIR_BLS12381_fexp(res);
    G3* result=malloc(sizeof(G3));
    result->z=res;
    return result;
}