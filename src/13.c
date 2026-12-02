#include <stdint.h>
#include <stdio.h>
#include "13.h"

uint8_t polyAdd(uint8_t a, uint8_t b){
    return a^b;
}

void printPoly(uint16_t a){
    if(a==0){
        printf("0");
        return;
    }
    int first = 1;
    for(int i = 15; i>=0; i--){
        if((a>>i)&1){
            if(first!=1){printf(" + ");}
            if(i==0){printf("1");}
            else if(i==1){printf("x");}
            else{printf("x^%d",i);}
            first = 0;
        }
    }
}

uint8_t polyMulty(uint8_t a, uint8_t b, uint16_t mod){
    uint16_t result = 0;
    uint16_t temp = a;

    while(b!=0){
        if(b&1){
            result ^= temp;
        }
        temp = temp<<1;
        if(temp&0x100){
            temp ^= mod;
        }
        b = b>>1;
    }
    return result;
}

uint8_t polyPower(uint8_t a, unsigned int n, uint16_t mod){
    uint8_t result = 1;

    while(n!=0){
        if(n&1){
            result = polyMulty(result,a,mod);
        }
        a = polyMulty(a,a,mod);
        n >>= 1;
    }
    return result;
}

uint8_t polyInverse(uint8_t a, uint16_t mod){
    if(a==0){return 0;}
    return polyPower(a,254,mod);
}

int polyDegree(uint16_t a){
    int degree = -1;
    while(a!=0){
        a >>= 1;
        degree++;
    }
    return degree;
}

uint16_t polyMod(uint16_t a, uint16_t b){
    if(b==0){return a;}
    int degreeB = polyDegree(b);

    while(a!=0 && polyDegree(a)>=degreeB){
        int shift = polyDegree(a)-degreeB;
        a ^= b<<shift;
    }
    return a;
}

int isIrreducible(uint16_t a){
    if(polyDegree(a)!=8){return 0;}

    for(uint16_t i = 2; i<32; i++){
        if(polyMod(a,i)==0){
            return 0;
        }
    }
    return 1;
}

void findAllMods(void){
    int count = 0;

    for(uint16_t i = 0x100; i<0x200; i++){
        if(isIrreducible(i)){
            printPoly(i);
            printf("\n");
            count++;
        }
    }
    printf("Total: %d\n",count);
}