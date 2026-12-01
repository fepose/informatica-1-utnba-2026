#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int contador_global = 0;

pthread_mutex_t mutex;

void * funcion_tarea(void * args);
int obtener_contador(void);
void establecer_contador(int valor);

int main(void){

    /* Declación de variable tipo pthread_t para almacenar el Thread ID */
    pthread_t thread_1, thread_2;

    /* Inicialización del mutex */
    pthread_mutex_init(&mutex, NULL);

    /* Creación de los threads */
    pthread_create(&thread_1, NULL, funcion_tarea, NULL);
    pthread_create(&thread_2, NULL, funcion_tarea, NULL);

    /* Se espera hasta que los threads hayan finalizado antes de continuar */
    pthread_join(thread_1, NULL);
    pthread_join(thread_2, NULL);

    /* Se destruye el mutex */
    pthread_mutex_destroy(&mutex);

    printf("Contador: %d\n", obtener_contador());

    return 0;

}

void * funcion_tarea(void * args){

    int contador;

    /* Se toma el mutex al comienzo de la zona crítica */
    pthread_mutex_lock(&mutex);

    contador = obtener_contador();  
    contador = contador + 1;
    establecer_contador(contador);

    /* Se libero el mutex al final de la zona crítica */
    pthread_mutex_unlock(&mutex);

    return NULL;

}

int obtener_contador(void){
   usleep(1000);
   return contador_global;
}

void establecer_contador(int valor){
   usleep(1000);
   contador_global = valor;
}







 



