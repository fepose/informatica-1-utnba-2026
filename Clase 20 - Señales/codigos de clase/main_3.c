#include <signal.h>
#include <stdio.h>
#include <unistd.h>

/* Variable global */
int sigint_counter = 0;

/* Prototipo */
void sigint_handler(int mySignal);

void sigint_handler(int mySignal){

   /* Incrementamos el contador */
    printf("Recibí SIGINT. Presionaste CTRL-C!\n");

   sigint_counter = sigint_counter + 1;

}

int main(void){

    struct sigaction act;

    /* Rellenamos la estructura sigaction */
    act.sa_handler = sigint_handler; /* Definimos el handler de la señal */
    sigemptyset(&act.sa_mask); /* Inicializamos la máscara de señales */
    sigaddset(&act.sa_mask, SIGINT); /* SIGINT queda bloqueada mientras se ejecuta el handler */
    act.sa_flags = 0; /* No utilizamos flags especiales. SA_SIGINFO si quiero que use sa_sigaction */

    /* Asociamos SIGINT con el handler */
    sigaction(SIGINT, &act, NULL);

    printf("Presionar CTRL-C varias veces!\n");
    while(sigint_counter < 5){
    }

    printf("SIGINT recibida %d veces\n", sigint_counter);
   
   return 0;  

}
