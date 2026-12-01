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

    Punto puntos[2] = {{3, 4}, {7, 8}};

    printf("Punto 1: (x,y) = (%d,%d)\n", puntos[0].x, puntos[0].y);
    printf("Punto 2: (x,y) = (%d,%d)\n", puntos[1].x, puntos[1].y);
    printf("La distancia entre p1 y p2 es: %f\n", calcular_distancia_puntos(puntos[0], puntos[1]));

    printf("Modifico punto 2 a: (x,y) = (10,12)\n");
    modificar_punto(&puntos[1]);
    printf("Punto 2 nuevo: (x,y) = (%d,%d)\n", puntos[1].x, puntos[1].y);
    printf("La nueva distancia entre p1 y p2 es: %f\n", calcular_distancia_puntos(puntos[0], puntos[1]));

    return 0;
}