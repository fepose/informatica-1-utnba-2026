#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* funcion_tarea(void *args);

int main(void){

    /* Declación de variable tipo pthread_t para almacenar el Thread ID */
    pthread_t thread_1, thread_2;

    /* Creación de dos nuevos threads */
    pthread_create(&thread_1, NULL, funcion_tarea, NULL);
    pthread_create(&thread_2, NULL, funcion_tarea, NULL);

    /* Finalizar el thread principal. No finaliza el proceso mientras existan otros threads ejecutándose */
    pthread_exit(NULL);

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