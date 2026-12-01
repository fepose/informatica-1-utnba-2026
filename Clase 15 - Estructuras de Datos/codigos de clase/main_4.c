#include <stdio.h>
#include <math.h>

typedef struct bits {
   unsigned char  b0:1;
   unsigned char  b1:1;
   unsigned char  b2:1;
   unsigned char  b3:1;
   unsigned char  b4:1;
   unsigned char  b5:1;
   unsigned char  b6:1;
   unsigned char  b7:1;
}BITS_t;

typedef union puerto {
   unsigned char  valor;
   BITS_t  bits;
}PUERTO_t;


void mostrar_estado_puerto(PUERTO_t P0){
    printf("\n\nb7\tb6\tb5\tb4\tb3\tb2\tb1\tb0\n");
    printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d \n\n \n", P0.bits.b7, P0.bits.b6, P0.bits.b5, P0.bits.b4, 
    P0.bits.b3, P0.bits.b2, P0.bits.b1, P0.bits.b0);
}

void set_bit(PUERTO_t *P0, int pos){
    unsigned char mascara;
    mascara = 1 << pos;
    P0->valor = P0->valor | mascara;
}

int main(void){

    PUERTO_t P0;
    P0.valor = 9;

    // Realizo una lectora del puerto
    printf("Direccion del valor P0 es: %p\n", &P0.valor);
    printf("Direccion de bits es: %p\n", &P0.bits);

    mostrar_estado_puerto(P0);

    // Escribo 0 en el bit 0
    P0.bits.b0 = 0;

    mostrar_estado_puerto(P0);

    modificar_bit(&P0, 7);
    mostrar_estado_puerto(P0);

    return 0;
}