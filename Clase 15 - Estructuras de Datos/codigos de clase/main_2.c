#include <stdio.h>
#include <math.h>

typedef struct Punto{
    int x;
    int y;
} Punto;


float calcular_distancia_puntos(Punto p1, Punto p2){
    return sqrt( pow((p2.x - p1.x), 2) + pow((p2.y - p1.y), 2) );
}

void modificar_punto(Punto *p){
    p->x = 10;
    p->y = 12;
}


int main(void){

    Punto p1 = {3, 4};
    Punto p2 = {7, 8};

    printf("Punto 1: (x,y) = (%d,%d)\n", p1.x, p1.y);
    printf("Punto 2: (x,y) = (%d,%d)\n", p2.x, p2.y);
    printf("La distancia entre p1 y p2 es: %f\n", calcular_distancia_puntos(p1, p2));

    printf("Modifico punto 2 a: (x,y) = (10,12)\n");
    modificar_punto(&p2);
    printf("Punto 2 nuevo: (x,y) = (%d,%d)\n", p2.x, p2.y);
    printf("La nueva distancia entre p1 y p2 es: %f\n", calcular_distancia_puntos(p1, p2));

    return 0;
}