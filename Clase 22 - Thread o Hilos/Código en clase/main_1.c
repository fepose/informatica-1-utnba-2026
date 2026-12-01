#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

/* Función a ajecutar por el nuevo thread */
void *funcion_tarea(void * args);

int main(void){

    /* Declación de variable tipo pthread_t para almacenar el Thread ID */
    pthread_t thread;

    /* Creación de thread que ejecutará la función "funcion_tarea" */
    pthread_create(&thread, NULL, funcion_tarea, NULL);

    /* Se espera hasta que el nuevo thread haya finalizado antes de
    continunar. Caso contrario, se corre riesgo que termine el proceso 
    (y el thread nuevo) antes de que el mismo finalice */
    pthread_join(thread, NULL);

    return 0;

}

void *funcion_tarea(void *args){

    pthread_t thread = pthread_self();

    printf("Ejecutando tarea ...\n");
    printf("Thread ID: %lu\n", (unsigned long)thread);

    sleep(1);

    printf("Ejecución de tarea finalizada ...\n");

    return NULL;
}
