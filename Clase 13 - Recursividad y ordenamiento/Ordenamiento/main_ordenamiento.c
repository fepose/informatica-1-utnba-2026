#include <stdio.h>

#define CANT 10
#define SI 1
#define NO 0

void intercambiar(int *a, int *b);
void mostrar_vector(int *vector, int cValores);
int ordenar_burbuja(int *vector, int cValores);
int ordenar_seleccion(int *vector, int cValores);

int main(void){
	
    int vBurbuja[CANT] =  {8, 3, 5, 1, 9, 4, 2, 7, 6, 0}; // {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int vSeleccion[CANT] =  {8, 3, 5, 1, 9, 4, 2, 7, 6, 0}; // {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int cBurbuja, cSeleccion;

    printf("Vector a ordenar: ");
    mostrar_vector(vBurbuja, CANT);

    cBurbuja = ordenar_burbuja(vBurbuja, CANT); 		
    cSeleccion = ordenar_seleccion(vSeleccion, CANT);
	
    printf("Vector ordenado con metodo burbuja: ");
    mostrar_vector(vBurbuja, CANT);

	printf("Vector ordenado con metodo de seleccion: ");
    mostrar_vector(vSeleccion, CANT);

    printf("Iteraciones: \n\t Método Burbuja: %d \n\t Método selección: %d \n", cBurbuja, cSeleccion);

    return 0;
}

void intercambiar(int *val_a, int *val_b){
    int aux;
    aux = *val_a;
    *val_a = *val_b;
    *val_b = aux;
}

void mostrar_vector(int *vector, int cValores){
	int i;
    for (i=0; i < cValores; i++)
        printf("%d ", vector[i]);
    printf("\n");
}


int ordenar_burbuja(int *vector, int cValores){
    
	int i, j = 0, iteraciones = 0, desordenado;

	desordenado = SI;
	while(desordenado){
		j++;
		desordenado = NO;
		for(i=0; i < (cValores-j); i++){
			iteraciones++;
			if(vector[i] > vector[i+1]){
				intercambiar(&vector[i], &vector[i+1]);
				desordenado = SI;
			}
		}
	}
    return iteraciones;
}


int ordenar_seleccion(int *vector, int cValores){
    
	int i, j, iteraciones = 0;

	for(j=0; j < (cValores - 1); j++){
		for(i=j+1; i < cValores; i++){
			iteraciones++;
			if(vector[j] > vector[i]){
				intercambiar(&vector[j], &vector[i]);
			}
		}
	}
    return iteraciones;
}

