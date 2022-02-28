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

int g1ByteSize(){
    //TODO Implement
}

void g1ToBytes(char *res, const G1 *a){
    //TODO Implement
}

G1* hashToG1(const char *bytes, int n){
    octet o = {n, n, bytes};
    G1 *r=malloc(sizeof(G1));
    r->p=malloc(sizeof(ECP_BLS12381));
    //ECP_BLS12381_mapit(r->p, &o); //TODO Seems to not be implemented yet. Check "standards" and Java impl
    return r;
} 

void g1Add(G1* a, const G1* b){
    ECP_BLS12381_add(a->p,b->p); 
}

void g1Sub(G1* a, const G1* b){
    ECP_BLS12381_sub(a->p,b->p); 
}

void g1Mul(G1* a, const Zp* b){
    ECP_BLS12381_mul(a->p,b->z); 
}

void g1InvMul(G1* a, const Zp* b){
    Zp aux;
    BIG_384_29_copy(aux.z,b->z);
    zpNeg(&aux);
    ECP_BLS12381_mul(a->p,aux.z); 
}

int g1IsUnity(const G1* a){
    return ECP_BLS12381_isinf(a->p);
}

G1* g1Copy(const G1* a){
    G1 * res=malloc(sizeof(G1));
    res->p=malloc(sizeof(ECP_BLS12381));
    ECP_BLS12381_copy(res->p,a->p);
    return res;
}

void g1CopyValue(G1* a, const G1* b){
    ECP_BLS12381_copy(a->p,b->p);
}

void g1Print(const G1* e){
    ECP_BLS12381_outputxyz(e->p);
}

void g1Free(G1* e){
    free(e->p);
    free(e);
}