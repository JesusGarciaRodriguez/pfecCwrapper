#include <Zp.h>
#include "types.h"
#include <stdio.h>
#include <stdlib.h>

#define P Modulus_BLS12381
//CURVE_Order_BLS12381
//Modulus_BLS12381

extern const BIG_384_29 P;
//TODO operations with P discard const (though it is not modified)

// TODO Not very efficient. We should try to manage internally modules (e.g., not applying modulo until it is necessary because of underlying representation)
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

void zpAdd (Zp *a, Zp *b){
    // Have to be careful with this kind of call (add method supports "overwriting", but need to investigate whether the whole library is designed that way)
    BIG_384_29_modadd(a->z,a->z,b->z,P); 
}

void zpMul (Zp *a, Zp *b){
    // Have to be careful with this kind of call (mul method supports "overwriting", but need to investigate whether others are designed that way)
    BIG_384_29_modmul(a->z,a->z,b->z,P); 
}

//TODO RANDOM BIG_384_29_randomnum(BIG_384_29 x, BIG_384_29 n, csprng *r);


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