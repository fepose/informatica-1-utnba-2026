#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

/* Estructura con los datos a enviar */
typedef struct Data{
   int a;
   int b;
} Data_t;

void * funcion_tarea(void * args);

int main(void){
    
    Data_t data;

   /* Declación de variable tipo pthread_t para almacenar el Thread ID */
   pthread_t thread;

    /* Declaración de variable donde se retorna el result. desde el thread */
    int * sum = NULL;

    /* Creación de un thread y pasaje de estructura por referencia como argumento */
    data.a = 1;
    data.b = 2;
    pthread_create(&thread, NULL, funcion_tarea, (void*) &data);

    /* Se espera hasta que el thread haya finalizado antes de continuar. */
    pthread_join(thread, (void**) &sum);

    /* Se imprime el resultado obtenido */
    printf("Resultado obtenido: %d\n", *sum);

    free(sum);

    return 0;

}

void * funcion_tarea(void * args){

    Data_t* valor = (Data_t*)args;
    int * result = NULL;

    printf("Dato 1: %d – Dato 2: %d\n", valor->a, valor->b);

    result = malloc(sizeof(int));
    if(result != NULL){
        *result = valor->a + valor->b;
        sleep(1);
        pthread_exit(result);
    }
    else
        pthread_exit(NULL);

    pthread_exit(result);
    
}



