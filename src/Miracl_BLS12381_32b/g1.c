#include <g1.h>
#include "types.h"
#include <stdio.h>
#include <stdlib.h>


G1* g1Generator(){
    G1 *r=malloc(sizeof(G1));
    r->p=malloc(sizeof(ECP_BLS12381));
    ECP_BLS12381_generator(r->p);
    return r;
}

G1* hashToG1(char *bytes, int n){
    octet o = {n, n, bytes};
    G1 *r=malloc(sizeof(G1));
    r->p=malloc(sizeof(ECP_BLS12381));
    //ECP_BLS12381_mapit(r->p, &o); //TODO Seems to not be implemented yet. Check "standards" and our Java impl
    return r;
} 

void g1Add (G1 *a, G1 *b){
    ECP_BLS12381_add(a->p,b->p); 
}

void g1Sub (G1 *a, G1 *b){
    ECP_BLS12381_sub(a->p,b->p); 
}

void g1Mul (G1 *a, Zp *b){
    ECP_BLS12381_mul(a->p,b->z); 
}

G1* g1Copy(G1* a){
    G1 * res=malloc(sizeof(G1));
    res->p=malloc(sizeof(ECP_BLS12381));
    ECP_BLS12381_copy(res->p,a->p);
    return res;
}

void g1CopyValue(G1* a,G1* b){
    ECP_BLS12381_copy(a->p,b->p);
}

void g1Print(G1 *e){
    ECP_BLS12381_outputxyz(e->p);
}

void g1Free(G1* e){
    free(e->p);
    free(e);
}