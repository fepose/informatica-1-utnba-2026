#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]){

    int i;
    char *pal = NULL;

    if(argc == 3){
        pal = (char*) malloc(atoi(argv[1]) * strlen(argv[2]) + (atoi(argv[1]) - 1) + 1);
        if(pal != NULL){
            
            pal[0] = '\0';

            for(i=0; i<atoi(argv[1]); i++){
                strcat(pal, argv[2]);
                if(i<(atoi(argv[1])-1))
                    strcat(pal, "-");
            }
        
            printf("Resultado: %s\n", pal);
            free(pal);
        }
        else{
            printf("Error en pedido de memoria.\n");
        }
    }
    else{
        printf("Cantidad de argumentos %d inválidos.\n", argc);
    }
    return 0;
}
