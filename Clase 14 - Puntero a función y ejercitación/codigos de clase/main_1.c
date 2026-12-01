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
    char operacion;

    float (*f_operacion) (float, float);

    printf("Ingrese el primer operando: ");
    scanf("%f", &oper_1);
    printf("Ingrese el segundo operando: ");
    scanf("%f", &oper_2);

    printf("Ingrese la operacion (+ - * /): ");
    scanf(" %c", &operacion);

    switch (operacion){
        case '+':
            f_operacion = suma;
            break;
        
        case '-':
            f_operacion = resta;
            break;

        case '*':
            f_operacion = multiplicar;
            break;

        case '/':
            f_operacion = dividir;
            break;
    
        default:
            printf("Opcion incorrecta.\n");
            break;
    }

    printf("El resultado es: %f \n", f_operacion(oper_1, oper_2));


    return 0;
}


