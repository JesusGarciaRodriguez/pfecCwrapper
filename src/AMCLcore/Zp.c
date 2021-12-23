#include <Zp.h>
#include <stdio.h>
#include <stdlib.h>


struct ZpImpl{
    int a;
};

void add (Zp *p, Zp *q){
    p->a+=q->a;
}

Zp* zpFromInt (int a){
    Zp * r=malloc(sizeof(Zp));
    r->a=a;
    return r;
}

void print(Zp *e){
    printf("%d",e->a);
}