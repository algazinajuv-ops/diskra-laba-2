#ifndef TASK13_H
#define TASK13_H
#include <stdint.h>

uint8_t polyAdd(uint8_t a, uint8_t b);
void printPoly(uint16_t a);
uint8_t polyMulty(uint8_t a, uint8_t b, uint16_t mod);
uint8_t polyPower(uint8_t a, unsigned int n, uint16_t mod);
uint8_t polyInverse(uint8_t a, uint16_t mod);
int polyDegree(uint16_t a);
uint16_t polyMod(uint16_t a, uint16_t b);
int isIrreducible(uint16_t a);
void findAllMods(void);

#endif