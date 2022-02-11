#include <g2.h>
#include "types.h"
#include <stdio.h>
#include <stdlib.h>


G2* g2Generator(){
    G2 *r=malloc(sizeof(G2));
    r->p=malloc(sizeof(ECP2_BLS12381));
    ECP2_BLS12381_generator(r->p);
    return r;
}

G2* hashToG2(char *bytes, int n){
    octet o = {n, n, bytes};
    G2 *r=malloc(sizeof(G2));
    r->p=malloc(sizeof(ECP2_BLS12381));
    //ECP2_BLS12381_mapit(r->p, &o); //TODO Seems to not be implemented yet. Check "standards" and our Java impl
    return r;
}


void g2Add (G2 *a, G2 *b){
    ECP2_BLS12381_add(a->p,b->p); 
}

void g2Sub (G2 *a, G2 *b){
    ECP2_BLS12381_sub(a->p,b->p); 
}

void g2Mul (G2 *a, Zp *b){
    ECP2_BLS12381_mul(a->p,b->z); 
}

G2* g2Copy(G2* a){
    G2 * res=malloc(sizeof(G2));
    res->p=malloc(sizeof(ECP2_BLS12381));
    ECP2_BLS12381_copy(res->p,a->p);
    return res;
}

void g2CopyValue(G2* a, G2* b){
    ECP2_BLS12381_copy(a->p,b->p);
}

void g2Print(G2 *e){
    ECP2_BLS12381_outputxyz(e->p);
}

void g2Free(G2* e){
    free(e->p);
    free(e);
}