#include <stdio.h>
#include <stdlib.h>

#define MAX_CANZONI 100

struct Canzone {
    char* titolo;
    char* nome;
    int minuti;
    int secondi;
};
void InserisciCanzone(struct Canzone** libreria, int* numeroCanzoni) {
    if (*numeroCanzoni >= MAX_CANZONI) {
        printf("Libreria piena!\n");
        return;
    }

    struct Canzone* nuova = (struct Canzone*)malloc(sizeof(struct Canzone));
    char buffer[100];

    printf("Titolo : ");
    scanf("%s", buffer);
    (*nuova).titolo = (char*)malloc(100);
    for (int i = 0; i < 100; i++) {
        (*nuova).titolo[i] = buffer[i];
        if (buffer[i] == '\0') break;
    }

    printf("Artista : ");
    scanf("%s", buffer);
    (*nuova).nome = (char*)malloc(100);
    for (int i = 0; i < 100; i++) {
        (*nuova).nome[i] = buffer[i];
        if (buffer[i] == '\0') break;
    }

    printf("Minuti: ");
    scanf("%d", &(*nuova).minuti);

    printf("Secondi: ");
    scanf("%d", &(*nuova).secondi);

    libreria[*numeroCanzoni] = nuova;
    (*numeroCanzoni)++;

    printf("Canzone aggiunta!\n");
}
void Visualizza(struct Canzone** libreria, int numeroCanzoni) {
    if (numeroCanzoni == 0) {
        printf("La libreria è vuota.\n");
        return;
    }

    printf("\n LIBRERIA \n");
    for (int i = 0; i < numeroCanzoni; i++) {
        printf("Canzone %d:\n", i + 1);
        printf("Titolo: %s\n", (*libreria[i]).titolo);
        printf("Artista: %s\n", (*libreria[i]).nome);
        printf("Durata: %d:%02d\n", (*libreria[i]).minuti, (*libreria[i]).secondi);
    }
}
void LiberaMemoria(struct Canzone** libreria, int numeroCanzoni) {
    for (int i = 0; i < numeroCanzoni; i++) {
        free((*libreria[i]).titolo);
        free((*libreria[i]).nome);
        free(libreria[i]);
    }
    free(libreria);
}

int main() {
    struct Canzone** libreria;
    int numeroCanzoni = 0;
    int scelta;

    libreria = (struct Canzone**)malloc(sizeof(struct Canzone*) * MAX_CANZONI);

    if (libreria == NULL) {
        printf("Errore di memoria.\n");
        return 1;
    }

    do {
        printf("\n MENU \n");
        printf("1 -> Aggiungi canzone\n");
        printf("2 -> Visualizza libreria\n");
        printf("3 -> Esci\n");
        printf("Scelta: ");
        scanf("%d", &scelta);

        if (scelta == 1) {
            InserisciCanzone(libreria, &numeroCanzoni);
        } else if (scelta == 2) {
            Visualizza(libreria, numeroCanzoni);
        } else if (scelta == 3) {
            LiberaMemoria(libreria, numeroCanzoni);
            printf("Programma terminato.\n");
        } else {
            printf("Scelta non valida.\n");
        }

    } while (scelta != 3);

    return 0;
}
