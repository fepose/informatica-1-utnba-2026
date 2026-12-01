#include <stdio.h>
#include <signal.h>

/* Prototipo del handler */
void sigfpe_handler(int mySignal);

void sigfpe_handler(int mySignal){

   printf("Recibí la señal SIGFPE (%d)\n", mySignal);
   printf("Se produjo una excepción de punto flotante\n");

}

int main(void){
   
    struct sigaction act;
    int res; int val_a = 1; int val_b = 0;

    /* Relleno la estructura sigaction */
    act.sa_handler = sigfpe_handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    /* Asociamos SIGFPE con nuestro handler */
    sigaction(SIGFPE, &act, NULL);

    printf("Calculando...\n");
    res = val_a / val_b;
    printf("El programa continúa después de la señal\n");

   return 0;  

}


