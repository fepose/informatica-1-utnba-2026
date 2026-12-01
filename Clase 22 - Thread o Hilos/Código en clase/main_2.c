#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

/* Estructura con los datos a enviar al thread */
typedef struct Data{
   int a;
   int b;
} Data_t;

/* Función a ajecutar por el nuevo thread */
void* funcion_tarea(void * args);

int main(void){

    Data_t data;

    /* Declación de variable tipo pthread_t para almacenar el Thread ID */
    pthread_t thread;

    /* Creación de thread y pasaje de estructura por referencia como argumento */
    data.a = 1;
    data.b = 2;

    pthread_create(&thread, NULL, funcion_tarea, (void*) &data);

    /* Se espera hasta que el thread haya finalizado antes de continuar */
    pthread_join(thread, NULL);

    return 0;

}

void* funcion_tarea(void *args){

    Data_t valor = *((Data_t*)args);

    printf("Ejecutando tarea ...\n");

    printf("Dato 1 pasado como argumento: %d\n", valor.a);
    printf("Dato 2 pasado como argumento: %d\n", valor.b);

    sleep(1);

    printf("Ejecucion de tarea finalizada ...\n");

    return NULL;

}
