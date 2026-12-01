#include <stdio.h>

int fFinobonacci(int numero){

    int resultado;

    if( (numero == 0) || (numero == 1))
        resultado = 1;
    else
        resultado = fFinobonacci(numero - 1) + fFinobonacci(numero - 2 );
    
    return resultado;

}

int main(void){

    int val;
    int i;

    printf("Ingrese un valor: \n");
    scanf("%d", &val);
    
    for(i=0; i < val; i++)
        printf("%d ", fFinobonacci(i));
    
    printf("\n");

    return 0;
}