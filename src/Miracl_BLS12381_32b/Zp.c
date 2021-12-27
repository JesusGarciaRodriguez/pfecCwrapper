#include <Zp.h>
#include <../lib/Miracl_BLS12381_32b/big_384_29.h>
#include <stdio.h>
#include <stdlib.h>


struct ZpImpl{
    BIG_384_29 z;
};

void add (Zp *p, Zp *q){
    // Have to be careful with this kind of call (add method supports "overwriting", but need to investigate whether the whole library is designed that way)
    BIG_384_29_add(p->z,p->z,q->z); 
}

Zp* zpFromInt (int a){
    Zp * r=malloc(sizeof(Zp));
    BIG_384_29_zero(r->z);
    BIG_384_29_inc(r->z,a);
    return r;
}

void print(Zp *e){
    BIG_384_29_output(e->z);
}

void zpFree(Zp* e){
    free(e);
}