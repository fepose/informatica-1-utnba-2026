#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>

// Número máximo de conexiones en cola de espera permitidas
#define BACKLOG 10

// Función encargada de atender la conexión correspondiente a cada thread
void *atender_cliente(void *args){
    
    // Mensaje que se envía al cliente
    char *mensaje = "Bienvenido! Conectado al servidor!";
    // Obtención del descriptor del socket del cliente
    int client_socket_fd = *(int *)args;
    // Liberación de la memoria reservada para el descriptor
    free(args);

    // Envío del mensaje al cliente
    if(send(client_socket_fd, mensaje, strlen(mensaje), 0) == -1)
        printf("Error en send().\n");
    else
        printf("Mensaje enviado al cliente.\n");

    sleep(30);

    // Cierre del socket correspondiente al cliente
    close(client_socket_fd);
    printf("Conexion con cliente finalizada.\n");

    // Finalización de la ejecución del thread
    pthread_exit(NULL);

}


int main(int argc, char* argv[]){
    
    int port, status, client_length, enable, error = 0;
    // File descriptor correspondiente al socket de escucha de conexiones entrantes
    int listen_socket_fd;
    // File descriptor correspondiente al socket de conexión con el cliente
    int client_socket_fd;
    // Estructura que contiene la información de dirección del servidor
    struct sockaddr_in server_data;
    // Estructura que contiene la información de dirección del cliente
    struct sockaddr_in client_data;
    // Identificador del thread creado para atender la conexión
    pthread_t thread;
    // Puntero al descriptor del socket del cliente que se transfiere al thread
    int *client_fd;

    /**********************************************
    ******        Obtención del Puerto       ******
    **********************************************/

     // Obtención del número de PUERTO recibido como argumento del programa
    if(argc < 2){
        printf("Debe ingresar el puerto como parametro.\n");
        printf("Uso: %s <PUERTO>\n", argv[0]);
        error = 1;
    }
    else{
        port = atoi(argv[1]);
        if(port == 0){
            printf("Puerto invalido.\n");
            error = 1;
        }
    }

    /**********************************************
    ******    Comienzo etapa del servidor    ******
    **********************************************/

    // Creación del socket de escucha con configuración para IPv4 y TCP
    if(!error){
        // int socket(int domain, int type, int protocol);
        listen_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
        if(listen_socket_fd == -1){
            printf("Error en socket().\n");
            error = 1;
        }
    }
    
    // Configuración de la información de dirección del servidor
    if(!error){
        server_data.sin_family = AF_INET;
        server_data.sin_addr.s_addr = INADDR_ANY;
        server_data.sin_port = htons(port);
        memset(&(server_data.sin_zero), 0, 8);

        // Configuración de la opción del socket para permitir la reutilización del puerto después del cierre del servidor
        enable = 1;
        status = setsockopt(listen_socket_fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable));
        if(status == -1){
            printf("Error en setsockopt().\n");
            error = 1;
        }
    }

    // Asociación del socket con la configuración de dirección IP y puerto especificada
    if(!error){
        // int bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen);
        status = bind(listen_socket_fd, (struct sockaddr *)&server_data, sizeof(server_data));
        if(status == -1){
            printf("Error en bind().\n");
            error = 1;
        }
    }

    // Configuración del socket de escucha para aceptar conexiones entrantes
    if(!error){
        // int listen(int sockfd, int backlog);
        status = listen(listen_socket_fd, BACKLOG);
        if(status == -1){
            printf("Error en listen().\n");
            error = 1;
        }
    }

    /**********************************************
    ******      Comienzo de conexiones       ******
    **********************************************/

    if(!error){

        // Indicación del estado de ejecución del servidor y del puerto utilizado
        printf("Servidor corriendo en el puerto: %d.\n", port);

        // Bucle de aceptación de conexiones mientras no se produzca un error
        while(!error){

            // Aceptación de la conexión entrante
            client_length = sizeof(struct sockaddr_in);
            // int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen);
            client_socket_fd = accept(listen_socket_fd, (struct sockaddr *)&client_data, (socklen_t *)&client_length);
            if(client_socket_fd == -1){
                printf("Error en accept().\n");
                error = 1;
            }
            else{
                // Visualización de la dirección IP del cliente conectado
                printf("Se obtuvo una conexion desde la IP: %s.\n", inet_ntoa((struct in_addr)client_data.sin_addr));
              
                // Reserva de memoria para almacenar el descriptor del socket del cliente
                client_fd = malloc(sizeof(int));
                if(client_fd == NULL){
                    printf("Error en malloc().\n");
                    close(client_socket_fd);
                }
                else{
                    // Almacenamiento del descriptor del socket del cliente en la memoria reservada
                    *client_fd = client_socket_fd;

                    // Creación del thread encargado de atender la conexión del cliente
                    status = pthread_create(&thread, NULL, atender_cliente, client_fd);
                    // Verificación del resultado de la creación del thread
                    if(status != 0){
                        printf("Error en pthread_create().\n");
                        free(client_fd);
                        close(client_socket_fd);
                    }
                    else{
                        // Configuración del thread como independiente
                        pthread_detach(thread);
                        printf("Thread creado correctamente\n");
                        // La función atender_cliente() es responsable del cierre del socket al finalizar la atención del cliente
                    }
                }
            }
        }

        // Cierre del socket de escucha.
        close(listen_socket_fd);
        printf("Servidor finalizado.\n");

    }

    return 0;

}