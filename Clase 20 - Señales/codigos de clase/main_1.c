#include <signal.h>
#include <stdio.h>

/* Variable global*/
int sigint_counter = 0;

/* Prototipo del handler */
void sigint_handler(int nsig);

void sigint_handler(int nsig){

    /* Ignoramos SIGINT mientras estamos ejecutando el handler */
    signal(SIGINT, SIG_IGN);

    /* Incremento contador */
    printf("Recibi SIGINT. Presionaste CTRL-C!\n");
    sigint_counter = sigint_counter + 1;

    /* Volvemos a establecer el handler (sino se asigna 
    automáticamente al handler default */
    signal(SIGINT, sigint_handler);

}


int main(void){

    /* Asociamos SIGINT con nuestro handler */
    signal(SIGINT, sigint_handler);

    printf("Presionar CTRL-C varias veces!\n");
   
    while(sigint_counter < 5){
    }

    printf("SIGINT recibida %d veces\n", sigint_counter);  
   
    return 0;  

}