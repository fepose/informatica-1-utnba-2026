#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

// Tamaño máximo del buffer de datos en bytes
#define BUFFER_MAX 100

int main(int argc, char* argv[]){

    int server_port, status, message_size, error = 0;
    char buffer[BUFFER_MAX];
    // File descriptor correspondiente al socket de conexión
    int client_socket_fd = -1;
    // Estructura que contiene la información de dirección del servidor
    struct sockaddr_in server_data;
    // Puntero a la estructura que contiene la información obtenida mediante gethostbyname() (retorna la dirección de IP)
    struct hostent* host_data;

    /**********************************************
    ******     Obtención del Puerto e IP     ******
    **********************************************/

    // Obtención de la dirección IP y del número de PUERTO recibidos como argumentos del programa
    if(argc < 3){
        printf("Debe ingresar la IP y el puerto como parametros.\n");
        printf("Uso: %s <IP> <PUERTO>\n", argv[0]);
        error = 1;
    }
    else{
        // Obtención de la dirección IP del servidor
        host_data = gethostbyname(argv[1]);
        if(host_data == NULL){
            printf("IP invalida.\n");
            error = 1;
        }
        else{ 
            // Obtención y conversión del número de puerto recibido como argumento
            server_port = atoi(argv[2]); 
            if(server_port == 0){ 
                printf("Puerto invalido.\n"); 
                error = 1; 
            } 
        } 
    }

    // Creación del socket con configuración para IPv4 y TCP
    if(!error){
        // int socket(int domain, int type, int protocol);
        client_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
        if(client_socket_fd == -1){
            printf("Error en socket().\n");
            error = 1;
        }
    }

    // Configuración de la información de dirección del servidor
    if(!error){
        server_data.sin_family = AF_INET;
        memcpy(&(server_data.sin_addr), host_data->h_addr_list[0], host_data->h_length);
        server_data.sin_port = htons(server_port);
        memset(&(server_data.sin_zero), 0, 8);
    }

    /**********************************************
    ****** Comienzo la conexión al servidor  ******
    **********************************************/

    // Establecimiento de la conexión entre el socket del cliente y el servidor
    if(!error){
        // int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen);
        status = connect(client_socket_fd, (struct sockaddr *)&server_data, sizeof(server_data));
        if(status == -1){
            printf("Error en connect().\n");
            error = 1;
        }
    }

    if(!error){
        // Confirmación del establecimiento de la conexión con el servidor
        printf("Cliente conectado al servidor.\n");

        // Reserva de un byte adicional para incorporar el carácter nulo '\0' al mensaje recibido
        //  ssize_t recv(int socket, void *buffer, size_t length, int flags);
        message_size = recv(client_socket_fd, buffer, BUFFER_MAX - 1, 0);
        if(message_size == -1){
            printf("Error en recv().\n");
            error = 1;
        }
        else if(message_size == 0){
            printf("El servidor cerro la conexion.\n");
            error = 1;
        }
        else{
            // Incorporación del carácter nulo al final del mensaje recibido
            buffer[message_size] = '\0';
            // Visualización del mensaje recibido desde el servidor
            printf("Servidor: %s\n", buffer);
            // Mantenimiento de la conexión durante 30 segundos
            printf("Cliente conectado. Esperando 30 segundos...\n");
            sleep(30);
            printf("Finalizando cliente.\n");
        }
    }

    // Cierre del socket si se encuentra abierto
    if(client_socket_fd != -1){
        close(client_socket_fd);
        printf("Conexion con servidor finalizada.\n");
    }

    return 0;

}



















