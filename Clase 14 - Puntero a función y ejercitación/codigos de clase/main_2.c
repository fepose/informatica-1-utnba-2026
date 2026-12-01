#include <stdio.h>

float suma(float oper_1, float oper_2){
    return oper_1 + oper_2;
}

float resta(float oper_1, float oper_2){
    return oper_1 - oper_2;
}

float multiplicar(float oper_1, float oper_2){
    return oper_1 * oper_2;
}

float dividir(float oper_1, float oper_2){
    float res = 0;
    if(oper_2 != 0)
        res = oper_1 / oper_2;
    return res;
}


int main(void){

    float oper_1, oper_2;
    int operacion;

    float (*f_operacion[4]) (float, float) = {suma, resta, multiplicar, dividir};

    printf("Ingrese el primer operando: ");
    scanf("%f", &oper_1);
    printf("Ingrese el segundo operando: ");
    scanf("%f", &oper_2);

    printf("Ingrese la operacion: \n (0) + \n (1) - \n (2) * \n (3) /\n ");
    scanf(" %d", &operacion);

    if( (operacion >= 0) && (operacion <= 3))
        printf("El resultado es: %f \n", f_operacion[operacion](oper_1, oper_2));
    else
        printf("Operacion invalida.\n");

    return 0;
    
}