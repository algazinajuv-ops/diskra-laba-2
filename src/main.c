#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>
#include "15.h"
#include "14.h"
#include "13.h"
#include "gcd_lcm.h"

void task13(){
    unsigned int inputA, inputB, inputMod;

    printf("введите два числа (0-255) и модуль (256-511): ");
    if(scanf("%u%u%u",&inputA,&inputB,&inputMod)!=3 ||
       inputA>255 || inputB>255 ||
       inputMod<256 || inputMod>511){
        printf("некорректный ввод\n");
        return;
    }

    uint8_t a = inputA;
    uint8_t b = inputB;
    uint16_t mod = inputMod;

    if(!isIrreducible(mod)){
        printf("модуль не является неприводимым полиномом\n");
        return;
    }

    printf("первый полином: ");
    printPoly(a);
    printf("\nвторой полином: ");
    printPoly(b);
    printf("\nмодуль: ");
    printPoly(mod);
    printf("\nсумма: ");
    printPoly(polyAdd(a,b));
    printf("\nпроизведение: ");
    printPoly(polyMulty(a,b,mod));
    printf("\nстепень первого полинома: %d",polyDegree(a));
    printf("\nстепень второго полинома: %d",polyDegree(b));
    printf("\nобратный элемент первого полинома: ");
    
    if(a==0){printf("не существует");}
    else{printPoly(polyInverse(a,mod));}

    printf("\nобратный элемент второго полинома: ");
    if(b==0){printf("не существует");}
    else{printPoly(polyInverse(b,mod));}

    printf("\nнахождение всех неприводимых многочленов:\n");
    findAllMods();
}


void task14(){
    int a, b, x, y;
    double base;
    int power;

    printf("введите два натуральных числа: ");
    if(scanf("%d%d",&a,&b)!=2 || a<1 || b<1){
        printf("некорректный ввод\n");
        return;
    }

    printf("НОД: %d\n",gcd(a,b));

    int d = extendedGcd(a,b,&x,&y);

    printf("расширенный алгоритм Евклида:\n");
    printf("НОД = %d, x = %d, y = %d\n",d,x,y);
    printf("соотношение Безу: %d*(%d) + %d*(%d) = %d\n",
           a,x,b,y,d);

    printf("\nвведите основание и неотрицательную степень: ");
    if(scanf("%lf%d",&base,&power)!=2 || power<0){
        printf("некорректный ввод\n");
        return;
    }

    printf("быстрое возведение в степень: %.6f\n",
           fastPower(base,power));

    int invGcd = inverseGcd(a,b);
    int invPower = inversePower(a,b);

    if(invGcd==-1 || invPower==-1){
        printf("обратного элемента не существует\n");
    }
    else{
        printf("обратный элемент через Евклида: %d\n",invGcd);
        printf("обратный элемент через степень: %d\n",invPower);
    }
}


void task15(){
    int n;

    printf("введите число: ");
    if(scanf("%d",&n)!=1 || n<1){
        printf("введено ненатуральное число\n");
        return;
    }

    printf("значение функции Мёбиуса: %d\n",Mebius(n));
    printf("количество делителей: %d\n",Tau(n));
    printf("значение функции Эйлера: %d\n",Euler(n));
    printf("сумма делителей: %lld\n",sumDel(n));
    printf("количество разных простых делителей: %d\n",numSimpleDev(n));
    printf("значение функции Кармайкла: %d\n",Carmichael(n));
    printf("значение функции Мангольдта: %.6f\n",Mangolt(n));
}


int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int taskNumber;

    printf("    menu\n");
    printf("13. номер 13\n");
    printf("14. номер 14\n");
    printf("15. номер 15\n");
    printf("0. выход\n");
    printf("выберите номер: ");

    if(scanf("%d",&taskNumber)!=1){
        printf("некорректный ввод\n");
        return 1;
    }

    switch(taskNumber){
        case 13:
            task13();
            break;
        case 14:
            task14();
            break;
        case 15:
            task15();
            break;
        case 0:
            return 0;
        default:
            printf("некорректный номер задачи\n");
            return 1;
    }

    return 0;
}