/**
    \file    cola.c
    \brief   Implementación de una cola dinámica mediante una lista enlazada.
    \date    2026.08.18
    \version 1.0.0
*/

//----------------
//--- Includes ---
//----------------

#include <stdio.h>
#include <stdlib.h>

//-----------------
//-- Estructuras --
//-----------------

typedef struct Elemento{
    int dato;
} Elemento;

typedef struct Nodo{
    Elemento elemento;
    struct Nodo* siguiente;
} Nodo;

typedef struct Cola{
    Nodo* cabeza;
} Cola;

typedef enum Estado{EXITO = 0, ERROR_FALLO_MEMORIA, ERROR_COLA_VACIA} Estado;

//----------------
//-- Prototipos --
//----------------

Cola* crear(void); // Crea una cola
Estado encolar(Cola* cola, Elemento elemento); // Inserta un elemento en la cola
Estado desencolar(Cola* cola, Elemento* elemento); // Quita un elemento de la cola
Estado consultar(Cola* cola, Elemento* elemento); // Devuelve el valor del próximo elemento a quitar de la cola (sin quitarlo)
void imprimir(Cola* cola); // Imprime el contenido de la cola
void destruir(Cola* cola); // Destruye la cola


/**
    \fn      int main(void)
    \brief   Función principal
    \date    2026.08.18
    \return  0 Si todo sale bien
*/

int main(void){

    Cola* cola = NULL;
    Elemento elemento;
    int i, error = 0;

    // Creo una cola como un tipo de dato abstracto
    cola = crear();

    if(cola == NULL){
        printf("Error! Cola no creada.\n");
        error = 1;
    }
    else{
        // Encolo los números del 1 al 5
        for(i = 1; i <= 5; i++){
            elemento.dato = i;

            if(encolar(cola, elemento) != EXITO){
                printf("Error! Memoria no asignada.\n");
                error = 1;
            }
            else{
                imprimir(cola);
            }
        }

        if(error == 0){
            // Desencolo un nodo
            if(desencolar(cola, &elemento) == EXITO){
                printf("Valor obtenido (desencolado): %d\n", elemento.dato);
            }
            else{
                printf("Error! La cola esta vacia.\n");
            }

            imprimir(cola);

            // Observo el valor del próximo nodo a desencolar sin desencolarlo
            if(consultar(cola, &elemento) == EXITO){
                printf("Valor obtenido (sin desencolar): %d\n", elemento.dato);
            }
            else{
                printf("Error! La cola esta vacia.\n");
            }

            imprimir(cola);

            // Desencolo un nodo
            if(desencolar(cola, &elemento) == EXITO){
                printf("Valor obtenido (desencolado): %d\n", elemento.dato);
            }
            else{
                printf("Error! La cola esta vacia.\n");
            }

            imprimir(cola);
        }

        // Destruyo la cola
        destruir(cola);
    }

    return 0;
}


/**
    \fn      Cola* crear(void)
    \brief   Crea una cola vacía y solicita memoria dinámica para almacenarla
    \date    2026.08.18
    \return  Puntero a la cola creada o NULL si no se pudo asignar memoria
*/

Cola* crear(void){

    Cola* cola = NULL;

    // Solicito memoria para almacenar los datos de la cola
    cola = (Cola*)malloc(sizeof(Cola));

    if(cola != NULL){
        cola->cabeza = NULL;
    }

    return cola;

}


/**
    \fn      Estado encolar(Cola* cola, Elemento elemento)
    \brief   Inserta un elemento al final de la cola
    \date    2026.08.18
    \param   cola Puntero a la cola donde se insertará el elemento
    \param   elemento Elemento que se desea insertar
    \return  Estado correspondiente al resultado de la operación
*/

Estado encolar(Cola* cola, Elemento elemento){

    Nodo* cabeza = cola->cabeza;
    Nodo* nuevo_nodo = NULL;
    Estado respuesta = EXITO;

    // Solicito memoria para el nuevo nodo
    nuevo_nodo = (Nodo*)malloc(sizeof(Nodo));

    if(nuevo_nodo == NULL){
        respuesta = ERROR_FALLO_MEMORIA;
    }
    else{
        // Inicializo el nuevo nodo
        nuevo_nodo->elemento = elemento;
        nuevo_nodo->siguiente = NULL;
        // Si la cola está vacía, inserto el nuevo nodo como cabeza
        if(cabeza == NULL){
            cola->cabeza = nuevo_nodo;
        }
        else{
            // Recorro la cola hasta llegar al último nodo
            while(cabeza->siguiente != NULL){
                cabeza = cabeza->siguiente;
            }
            cabeza->siguiente = nuevo_nodo; // El último nodo apunta al nuevo nodo
        }
    }

    return respuesta;

}


/**
    \fn      Estado desencolar(Cola* cola, Elemento* elemento)
    \brief   Quita el elemento ubicado al comienzo de la cola
    \date    2026.08.18
    \param   cola Puntero a la cola de la cual se quitará el elemento
    \param   elemento Puntero donde se almacenará el elemento eliminado
    \return  Estado correspondiente al resultado de la operación
*/

Estado desencolar(Cola* cola, Elemento* elemento){

    Nodo* cabeza = cola->cabeza;
    Estado respuesta = EXITO;

    // Verifico si la cola está vacía
    if(cabeza == NULL){
        respuesta = ERROR_COLA_VACIA;
    }
    else{
        *elemento = cabeza->elemento; // Retorno por referencia el valor almacenado en el nodo
        cola->cabeza = cabeza->siguiente; // Modifico la dirección de comienzo de la cola a la del próximo nodo
        free(cabeza); // Libero la memoria correspondiente al nodo removido
    }

    return respuesta;

}


/**
    \fn      Estado consultar(Cola* cola, Elemento* elemento)
    \brief   Consulta el próximo elemento a desencolar sin quitarlo de la cola
    \date    2026.08.18
    \param   cola Puntero a la cola que se desea consultar
    \param   elemento Puntero donde se almacenará el elemento consultado
    \return  Estado correspondiente al resultado de la operación
*/

Estado consultar(Cola* cola, Elemento* elemento){

    Nodo* cabeza = cola->cabeza;
    Estado respuesta = EXITO;

    // Verifico si la cola está vacía
    if(cabeza == NULL){
        respuesta = ERROR_COLA_VACIA;
    }
    else{
        *elemento = cabeza->elemento; // Retorno por referencia el valor almacenado en la cabeza
    }

    return respuesta;

}


/**
    \fn      void imprimir(Cola* cola)
    \brief   Imprime el contenido de la cola desde el comienzo hasta el final
    \date    2026.08.18
    \param   cola Puntero a la cola que se desea imprimir
*/

void imprimir(Cola* cola){

    Nodo* cabeza = cola->cabeza;

    // Imprimo el contenido de la cola nodo a nodo
    printf("Contenido de la cola: ");
    printf("CABEZA --> ");

    // Recorro la cola desde la cabeza hasta el último nodo
    while(cabeza != NULL){
        printf("%d --> ", cabeza->elemento.dato);
        cabeza = cabeza->siguiente;
    }

    printf("NULL\n");

}


/**
    \fn      void destruir(Cola* cola)
    \brief   Libera la memoria utilizada por la cola y sus nodos
    \date    2026.08.18
    \param   cola Puntero a la cola que se desea destruir
*/

void destruir(Cola* cola){

    // Variable auxiliar para no perder la referencia
    Nodo* cabeza = cola->cabeza;

    // Libero la memoria nodo a nodo hasta vaciar la cola
    while(cabeza != NULL){
        cola->cabeza = cabeza->siguiente;
        free(cabeza);
        cabeza = cola->cabeza;
    }
    
    free(cola); // Libero la memoria de la estructura Cola
    
}