/*
 * GOBELINS BBS CLIENT v0.3 - Network Client (Windows Compatible)
 * Protocole Phronesis - 1987
 */

#ifdef _WIN32
    #define _CRT_SECURE_NO_WARNINGS
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define close closesocket
    #define usleep(x) Sleep((x)/1000)
    /* Windows doesn't have strtok_r, use strtok_s or regular strtok */
    #define strtok_r(str, delim, saveptr) strtok(str, delim)
#else
    #include <unistd.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_SERVER "193.250.231.98"
#define PORT 1337
#define BUFFER_SIZE 4096

int server_socket = -1;

/* Prototypes */
int init_network(void);
void cleanup_network(void);
int connect_to_server(char* server_ip);
void disconnect_from_server(void);
int send_command(char* command);
void receive_response(char* buffer, int buffer_size);
void afficher_menu(void);
void lire_messages_reseau(void);
void ecrire_message_reseau(void);
void afficher_info_serveur(void);

int main(int argc, char* argv[])
{
    char server_ip[16];
    int choix;

    printf("===============================================\n");
    printf("     GOBELINS BBS CLIENT v0.3 - RESEAU       \n");
    printf("===============================================\n");
    printf("   Bulletin Board Network - Oct 1987         \n");
    printf("===============================================\n\n");

    /* Initialize network (Windows needs this) */
    if(init_network() < 0) {
        printf("Erreur initialisation reseau!\n");
        return 1;
    }

    /* Determine server IP */
    if(argc > 1) {
        strcpy(server_ip, argv[1]);
    } else {
        strcpy(server_ip, DEFAULT_SERVER);
    }

    printf("Connexion au serveur BBS: %s:%d\n", server_ip, PORT);

    /* Connect to server */
    if(connect_to_server(server_ip) < 0) {
        printf("ERREUR: Impossible de se connecter au serveur!\n");
        printf("Verifiez que le serveur BBS est demarre.\n");
        cleanup_network();
        return 1;
    }

    printf("Connexion etablie!\n\n");

    /* Receive welcome message */
    char welcome[BUFFER_SIZE];
    receive_response(welcome, sizeof(welcome));
    printf("%s\n", welcome);

    /* Main loop */
    while(1) {
        afficher_menu();
        printf("Votre choix: ");
        scanf("%d", &choix);
        getchar(); /* consume newline */

        switch(choix) {
            case 1:
                lire_messages_reseau();
                break;
            case 2:
                ecrire_message_reseau();
                break;
            case 3:
                afficher_info_serveur();
                break;
            case 4:
                printf("Deconnexion...\n");
                send_command("QUIT");
                disconnect_from_server();
                cleanup_network();
                return 0;
            default:
                printf("Choix invalide!\n");
        }

        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
    }

    return 0;
}

int init_network(void)
{
#ifdef _WIN32
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (result != 0) {
        printf("WSAStartup failed: %d\n", result);
        return -1;
    }
#endif
    return 0;
}

void cleanup_network(void)
{
#ifdef _WIN32
    WSACleanup();
#endif
}

int connect_to_server(char* server_ip)
{
    struct sockaddr_in server_addr;

    /* Create socket */
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket < 0) {
        perror("Erreur creation socket");
        return -1;
    }

    /* Configure server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if(inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        printf("Adresse IP invalide: %s\n", server_ip);
        close(server_socket);
        return -1;
    }

    /* Connect */
    if(connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Erreur connexion");
        close(server_socket);
        return -1;
    }

    return 0;
}

void disconnect_from_server(void)
{
    if(server_socket >= 0) {
        close(server_socket);
        server_socket = -1;
    }
}

int send_command(char* command)
{
    if(server_socket < 0) return -1;

    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "%s\n", command);

    return send(server_socket, buffer, strlen(buffer), 0);
}

void receive_response(char* buffer, int buffer_size)
{
    if(server_socket < 0) return;

    memset(buffer, 0, buffer_size);
    int total_bytes = 0;
    int bytes;

    /* Receive until we have the full response */
    while(total_bytes < buffer_size - 1) {
        bytes = recv(server_socket, buffer + total_bytes, buffer_size - total_bytes - 1, 0);

        if(bytes <= 0) break;

        total_bytes += bytes;
        buffer[total_bytes] = '\0';

        /* Stop if we find "END_MESSAGES" for lists */
        if(strstr(buffer, "END_MESSAGES\n") != NULL) {
            break;
        }

        /* Stop after first line for other commands */
        if(strncmp(buffer, "MESSAGES:", 9) != 0 && strchr(buffer, '\n')) {
            break;
        }

        /* Small delay to let server respond */
        usleep(1000);
    }
}

void afficher_menu(void)
{
    printf("\n=== MENU PRINCIPAL - RESEAU ===\n");
    printf("1. Lire les messages du serveur\n");
    printf("2. Poster un nouveau message\n");
    printf("3. Informations serveur\n");
    printf("4. Deconnexion\n\n");
}

void lire_messages_reseau(void)
{
    char response[BUFFER_SIZE];

    printf("\n=== MESSAGES DU SERVEUR BBS ===\n\n");

    /* Send LIST command */
    if(send_command("LIST") < 0) {
        printf("Erreur communication serveur.\n");
        return;
    }

    /* Receive response */
    receive_response(response, sizeof(response));

    /* Parse response - manual approach for Windows compatibility */
    char* response_copy = malloc(strlen(response) + 1);
    strcpy(response_copy, response);

    /* Find first line */
    char* current_pos = response_copy;
    char* line_end = strchr(current_pos, '\n');
    if(!line_end) {
        printf("Reponse malformee du serveur.\n");
        free(response_copy);
        return;
    }

    *line_end = '\0';  // Terminate first line
    int message_count = 0;

    if(strncmp(current_pos, "MESSAGES:", 9) == 0) {
        sscanf(current_pos + 9, "%d", &message_count);

        if(message_count == 0) {
            printf("Aucun message sur le serveur.\n");
            free(response_copy);
            return;
        }

        printf("Messages disponibles: %d\n\n", message_count);

        /* Move to next line */
        current_pos = line_end + 1;
        int msg_displayed = 0;

        /* Process each message line */
        while(*current_pos != '\0' && msg_displayed < message_count) {
            /* Find end of current line */
            line_end = strchr(current_pos, '\n');
            if(!line_end) line_end = current_pos + strlen(current_pos);

            /* Extract current line */
            int line_len = line_end - current_pos;
            char current_line[1024];
            strncpy(current_line, current_pos, line_len);
            current_line[line_len] = '\0';

            /* Check if this is the END_MESSAGES line */
            if(strcmp(current_line, "END_MESSAGES") == 0) {
                break;
            }

            /* Parse message fields manually */
            char* field_start = current_line;
            char* field_end;
            char fields[4][256];  // id, author, date, content
            int field_count = 0;

            /* Extract each field separated by | */
            for(int i = 0; i < 4 && field_start && *field_start; i++) {
                if(i < 3) {  // For first 3 fields, find next |
                    field_end = strchr(field_start, '|');
                    if(!field_end) break;

                    int field_len = field_end - field_start;
                    strncpy(fields[i], field_start, field_len);
                    fields[i][field_len] = '\0';

                    field_start = field_end + 1;
                } else {  // Last field is rest of line
                    strcpy(fields[i], field_start);
                }
                field_count++;
            }

            /* Display message if all fields parsed */
            if(field_count == 4) {
                printf("Message #%s - %s - De: %s\n", fields[0], fields[2], fields[1]);
                printf("%s\n", fields[3]);
                printf("-----------------------------------\n");
                msg_displayed++;
            }

            /* Move to next line */
            if(*line_end == '\n') {
                current_pos = line_end + 1;
            } else {
                break;  // End of string
            }
        }

        printf("\nTotal affiches: %d/%d\n", msg_displayed, message_count);
    } else {
        printf("Erreur communication avec le serveur.\n");
        printf("Reponse: [%s]\n", response_copy);
    }

    free(response_copy);
}

void ecrire_message_reseau(void)
{
    char author[32];
    char content[512];
    char command[600];
    char response[BUFFER_SIZE];

    printf("\n=== NOUVEAU MESSAGE - RESEAU ===\n");

    printf("Votre nom/pseudo: ");
    fgets(author, sizeof(author), stdin);
    author[strlen(author)-1] = '\0'; /* Remove newline */

    printf("Votre message: ");
    fgets(content, sizeof(content), stdin);
    content[strlen(content)-1] = '\0'; /* Remove newline */

    /* Build POST command */
    snprintf(command, sizeof(command), "POST|%s|%s", author, content);

    /* Send to server */
    if(send_command(command) < 0) {
        printf("Erreur envoi au serveur.\n");
        return;
    }

    /* Receive confirmation */
    receive_response(response, sizeof(response));

    if(strncmp(response, "OK", 2) == 0) {
        printf("Message envoye avec succes!\n");
        printf("Reponse serveur: %s", response);
    } else {
        printf("Erreur lors de l'envoi:\n");
        printf("%s", response);
    }
}

void afficher_info_serveur(void)
{
    char response[BUFFER_SIZE];

    printf("\n=== INFORMATIONS SERVEUR ===\n");

    /* Get message count */
    if(send_command("COUNT") < 0) {
        printf("Erreur communication serveur.\n");
        return;
    }

    receive_response(response, sizeof(response));

    if(strncmp(response, "COUNT:", 6) == 0) {
        int current, max;
        sscanf(response + 6, "%d/%d", &current, &max);
        printf("Messages stockes: %d/%d\n", current, max);
        printf("Espace disponible: %d messages\n", max - current);
    }

    printf("Serveur: BBS Gobelins v0.3\n");
    printf("Protocole: Phronesis Network\n");
    printf("Port: %d\n", PORT);
}
