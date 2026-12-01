#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

/* Función a ajecutar por el nuevo thread */
void *funcion_tarea(void * args);

int main(void){

    /* Declación de variable tipo pthread_t para almacenar el Thread ID */
    pthread_t thread;

    /* Creación de nuevo thread que ejecutará la función "funcion_tarea" */
    pthread_create(&thread, NULL, funcion_tarea, NULL);

    /* Se marca el thread como detached */
    pthread_detach(thread);

    printf("El thread principal continua su ejecución\n");

    /* Se espera un tiempo a fin de que termine de ejecutarse el thread */
    sleep(3);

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
