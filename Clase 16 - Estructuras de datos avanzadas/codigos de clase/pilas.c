/**
    \file    pila.c
    \brief   Implementación de una pila dinámica mediante una lista enlazada.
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

typedef struct Pila{
    Nodo* cabeza;
} Pila;

typedef enum Estado{EXITO = 0, ERROR_FALLO_MEMORIA, ERROR_PILA_VACIA} Estado;

//----------------
//-- Prototipos --
//----------------

Pila* crear(void); 
Estado apilar(Pila* pila, Elemento elemento); // Inserta un elemento en la pila
Estado desapilar(Pila* pila, Elemento* elemento); // Quita un elemento de la pila
Estado consultar(Pila* pila, Elemento* elemento); // Devuelve el valor del próximo elemento a quitar de la pila (sin quitarlo)
void imprimir(Pila* pila); // Imprime el contenido de la pila
void destruir(Pila* pila); // Destruye la pila


/**
    \fn      int main(void)
    \brief   Función principal
    \date    2026.08.18
    \return  0 Si todo sale bien
*/

int main(void){

    Pila* pila = NULL;
    Elemento elemento;
    int i, error = 0;

    // Creo una pila
    pila = crear();

    if(pila == NULL){
        printf("Error: no se pudo crear la pila.\n");
    }
    else{
        // Apilo los números del 1 al 5
        for(i = 1; i <= 5; i++){
            elemento.dato = i;

            if(apilar(pila, elemento) != EXITO){
                printf("Error: no se pudo asignar memoria.\n");
                error = 1;
            }
            else{
                imprimir(pila);
            }
        }

        if(error == 0){
            // Desapilo un elemento
            if(desapilar(pila, &elemento) == EXITO){
                printf("Valor obtenido (desapilado): %d\n", elemento.dato);
            }
            else{
                printf("Error: la pila está vacía.\n");
            }
            // imprimo los elementos de la pila
            imprimir(pila);

            // Consulto el próximo elemento a desapilar sin quitarlo
            if(consultar(pila, &elemento) == EXITO){
                printf("Valor obtenido (sin desapilar): %d\n", elemento.dato);
            }
            else{
                printf("Error: la pila está vacía.\n");
            }
            // imprimo los elementos de la pila
            imprimir(pila);


            // Desapilo otro elemento
            if(desapilar(pila, &elemento) == EXITO){
                printf("Valor obtenido (desapilado): %d\n", elemento.dato);
            }
            else{
                printf("Error: la pila está vacía.\n");
            }
            // imprimo los elementos de la pila
            imprimir(pila);
        }
        // Destruyo la pila
        destruir(pila);
    }

    return 0;
}


/**
    \fn      Pila* crear(void)
    \brief   Crea una pila vacía y solicita memoria dinámica para ella
    \date    2026.08.18
    \return  Puntero a la pila creada o NULL si no se pudo asignar memoria
*/

Pila* crear(void){

    Pila* pila = NULL;

    // Solicito memoria para la pila
    pila = (Pila*)malloc(sizeof(Pila));

    if(pila != NULL){
        pila->cabeza = NULL;
    }

    return pila;

}


/**
    \fn      Estado apilar(Pila* pila, Elemento elemento)
    \brief   Inserta un elemento en la cabeza de la pila
    \date    2026.08.18
    \param   pila Puntero a la pila donde se insertará el elemento
    \param   elemento Elemento que se desea insertar
    \return  Estado correspondiente al resultado de la operación
*/

Estado apilar(Pila* pila, Elemento elemento){

    Estado respuesta = EXITO;
    Nodo* cabeza = pila->cabeza;
    Nodo* nuevo_nodo = NULL;

    // Solicito memoria para el nuevo nodo
    nuevo_nodo = (Nodo*)malloc(sizeof(Nodo));

    if(nuevo_nodo == NULL){
        respuesta = ERROR_FALLO_MEMORIA;
    }
    else{
        // Inicializo el nuevo nodo
        nuevo_nodo->elemento = elemento;
        nuevo_nodo->siguiente = NULL;
        // El nuevo nodo apunta al nodo que actualmente está en la cabeza
        nuevo_nodo->siguiente = cabeza;
        // El nuevo nodo pasa a ser la cabeza de la pila
        pila->cabeza = nuevo_nodo;
    }

    return respuesta;

}


/**
    \fn      Estado desapilar(Pila* pila, Elemento* elemento)
    \brief   Quita el elemento ubicado en la cabeza de la pila
    \date    2026.08.18
    \param   pila Puntero a la pila de la cual se quitará el elemento
    \param   elemento Puntero donde se almacenará el elemento eliminado
    \return  Estado correspondiente al resultado de la operación
*/

Estado desapilar(Pila* pila, Elemento* elemento){

    Estado respuesta = EXITO;

    Nodo* cabeza = pila->cabeza;

    // Verifico si la pila está vacía
    if(cabeza == NULL){
        respuesta = ERROR_PILA_VACIA;
    }
    else{
        // Devuelvo por referencia el elemento almacenado en el nodo
        *elemento = cabeza->elemento;
        // La cabeza pasa a ser el siguiente nodo
        pila->cabeza = cabeza->siguiente;
        // Libero la memoria del nodo eliminado
        free(cabeza);
    }

    return respuesta;

}


/**
    \fn      Estado consultar(Pila* pila, Elemento* elemento)
    \brief   Consulta el elemento ubicado en la cabeza de la pila sin quitarlo
    \date    2026.08.18
    \param   pila Puntero a la pila que se desea consultar
    \param   elemento Puntero donde se almacenará el elemento consultado
    \return  Estado correspondiente al resultado de la operación
*/

Estado consultar(Pila* pila, Elemento* elemento){

    Estado respuesta = EXITO;

    Nodo* cabeza = pila->cabeza;

    // Verifico si la pila está vacía
    if(cabeza == NULL){
        respuesta = ERROR_PILA_VACIA;
    }
    else{
        // Retorno por referencia el valor almacenado en la cabeza
        *elemento = cabeza->elemento;
    }

    return respuesta;

}


/**
    \fn      void imprimir(Pila* pila)
    \brief   Imprime el contenido de la pila desde la cabeza hasta el último nodo
    \date    2026.08.18
    \param   pila Puntero a la pila que se desea imprimir
*/

void imprimir(Pila* pila){

    Nodo* cabeza = pila->cabeza;

    // Imprimo el contenido de la pila nodo a nodo.
    printf("Contenido de la pila: ");
    printf("CABEZA --> ");

    // Recorro la pila desde la cabeza hasta el último nodo
    while(cabeza != NULL){
        printf("%d --> ", cabeza->elemento.dato);
        cabeza = cabeza->siguiente;
    }

    printf("NULL\n");

}


/**
    \fn      void destruir(Pila* pila)
    \brief   Libera la memoria utilizada por todos los nodos de la pila
    \date    2026.08.18
    \param   pila Puntero a la pila que se desea destruir
*/

void destruir(Pila* pila){

    Nodo* cabeza = pila->cabeza;

    // Libero la memoria de todos los nodos
    while(cabeza != NULL){
        pila->cabeza = cabeza->siguiente;
        free(cabeza);
        cabeza = pila->cabeza;
    }
    // Libero la memoria de la estructura Pila
    free(pila);

}






















