#include <Zp.h>
#include "types.h"
#include <stdio.h>
#include <stdlib.h>

#define P Modulus_BLS12381
//CURVE_Order_BLS12381
//Modulus_BLS12381

extern const BIG_384_29 P;
//TODO operations with P discard const (though it is not modified)

// TODO Not the most efficient. We should try to manage internally modules (e.g., not applying modulo until it is necessary because of underlying representation)
// TODO Check Field Point in miracl/core 

Zp* zpFromInt (int a){
    Zp * r=malloc(sizeof(Zp));
    BIG_384_29_zero(r->z);
    BIG_384_29_inc(r->z,a);
    BIG_384_29_mod(r->z,P);
    return r;
}

Zp* zpRandom(ranGen *rg){
    Zp *r=malloc(sizeof(Zp));
    BIG_384_29_randomnum(r->z,P,rg->rg);
    return r;
}

void zpRandomValue(ranGen *rg, Zp *r){
    BIG_384_29_randomnum(r->z,P,rg->rg);
}

void zpAdd (Zp *a, Zp *b){
    // Have to be careful with this kind of call (add method supports "overwriting", but need to investigate whether the whole library is designed that way)
    BIG_384_29_modadd(a->z,a->z,b->z,P); 
}

void zpSub(Zp* a, Zp* b){
    if(BIG_384_29_comp(a->z,b->z)<0){
        BIG_384_29 aux;
         // First ensure that LHS and RHS are reduce mod p
        BIG_384_29_mod(a->z,P);
        BIG_384_29_mod(b->z,P);
         // Reverse the LHS and RHS to get the absolute value of the subtraction
        BIG_384_29_sub(aux,b->z,a->z);
         // Finally subtract the absolute value from the modulus (p) to end up with the corect result mod p
        BIG_384_29_copy(a->z,P);
        BIG_384_29_sub(a->z,a->z,aux);
    }else
        BIG_384_29_sub(a->z,a->z,b->z);
}

void zpMul (Zp *a, Zp *b){
    // Have to be careful with this kind of call (mul method supports "overwriting", but need to investigate whether others are designed that way)
    BIG_384_29_modmul(a->z,a->z,b->z,P); 
}

void zpNeg(Zp* a){
    BIG_384_29_modneg(a->z,a->z,P);
}

int zpEquals(Zp* a, Zp* b){
    return BIG_384_29_comp(a->z,b->z)==0;
}

Zp* zpCopy(Zp* a){
    Zp * r=malloc(sizeof(Zp));
    BIG_384_29_copy(r->z,a->z);
    return r;
}

void zpCopyValue(Zp* a,Zp* b){
    BIG_384_29_copy(a->z,b->z);
}

void zpPrint(Zp *e){
    BIG_384_29_output(e->z);
}

void zpFree(Zp* e){
    free(e);
}