#include <signal.h>
#include <stdio.h>
#include <unistd.h>

/* Variables globales */
int sigint_counter = 0;
int loop_flag = 1;

/* Prototipos */
void sigint_handler(int nsig);
void sigalrm_handler(int nsig);

void sigalrm_handler(int nsig){

    /* Ignoramos SIGALRM mientras ejecutamos el handler */
    signal(SIGALRM, SIG_IGN);

    /* Modificamos el flag para salir del bucle */
    loop_flag = 0;
    printf("Recibi SIGALRM. Alarma!\n");

}

void sigint_handler(int nsig){

    /* Ignoramos SIGINT mientras ejecutamos el handler */
    signal(SIGINT, SIG_IGN);

    /* Incrementamos el contador */
    printf("Recibi SIGINT. Presionaste CTRL-C!\n");
    sigint_counter = sigint_counter + 1;

    /* Volvemos a establecer el handler */
    signal(SIGINT, sigint_handler);

}

int main(void){

    /* Definimos los handlers de las señales */
    signal(SIGINT, sigint_handler);
    signal(SIGALRM, sigalrm_handler);

    /* Programamos una alarma para dentro de 15 segundos */
    alarm(15);

    /* Trapeamos la señal SIGINT (CTRL-C) */
    printf("Presionar CTRL-C varias veces. Tenés 15 segundos.\n");
    while(loop_flag){
    }
    printf("Finalizando. SIGINT recibida %d veces\n", sigint_counter); 
   
   return 0;  
}


