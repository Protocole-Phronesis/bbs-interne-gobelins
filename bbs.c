/*
 * GOBELINS BBS v0.1 - Simple Bulletin Board System
 * Projet p.hronesis - Gobelins 1987
 *
 * Version de test - fonctionnalites de base uniquement
 * Compile avec Turbo C 1.5
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 10
#define MAX_MSG_LENGTH 256

typedef struct {
    char author[32];
    char content[MAX_MSG_LENGTH];
    int msg_id;
} Message;

Message messages[MAX_MESSAGES];
int msg_count = 0;

/* Prototypes */
void afficher_menu(void);
void lire_messages(void);
void ecrire_message(void);
void init_messages(void);

int main(void)
{
    int choix;

    printf("===============================================\n");
    printf("     GOBELINS BBS v0.1 - VERSION TEST        \n");
    printf("===============================================\n");
    printf("   Bulletin Board experimental - Oct 1987     \n");
    printf("===============================================\n\n");

    init_messages();

    while(1) {
        afficher_menu();
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                lire_messages();
                break;
            case 2:
                ecrire_message();
                break;
            case 3:
                printf("Au revoir!\n");
                exit(0);
            default:
                printf("Choix invalide!\n");
        }

        printf("\nAppuyez sur Entree pour continuer...");
        getchar();
        getchar();
    }

    return 0;
}

void afficher_menu(void)
{
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("1. Lire les messages\n");
    printf("2. Ecrire un message\n");
    printf("3. Quitter\n\n");
}

void init_messages(void)
{
    /* TODO: stocker les messages depuis un server encrypté */
    strcpy(messages[0].author, "Mathieu");
    strcpy(messages[0].content, "Premier test du systeme BBS. Ca marche!");
    messages[0].msg_id = 1;

    strcpy(messages[1].author, "Sylvie");
    strcpy(messages[1].content, "Salut! Super idee ce BBS. On pourra partager des infos sur les profs maintenant. ;)");
    messages[1].msg_id = 2;

    msg_count = 2;
}

void lire_messages(void)
{
    int i;

    printf("\n=== MESSAGES DU BBS ===\n\n");

    if(msg_count == 0) {
        printf("Aucun message.\n");
        return;
    }

    for(i = 0; i < msg_count; i++) {
        printf("Message #%d - De: %s\n", messages[i].msg_id, messages[i].author);
        printf("%s\n", messages[i].content);
        printf("-----------------------------------\n");
    }
}

void ecrire_message(void)
{
    if(msg_count >= MAX_MESSAGES) {
        printf("BBS plein! (max %d messages)\n", MAX_MESSAGES);
        return;
    }

    printf("\n=== NOUVEAU MESSAGE ===\n");

    printf("Votre nom: ");
    scanf("%s", messages[msg_count].author);

    printf("Votre message: ");
    getchar(); /* consume newline */
    fgets(messages[msg_count].content, MAX_MSG_LENGTH, stdin);

    /* Remove trailing newline */
    messages[msg_count].content[strlen(messages[msg_count].content)-1] = '\0';

    messages[msg_count].msg_id = msg_count + 1;
    msg_count++;

    printf("Message ajoute!\n");
}
