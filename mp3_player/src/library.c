#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> //idk what is this bitch

#include "music.h" //hede l file ili fil include folder ili 3ayatna fih lil lezem fi lezem :)

// Nettoie une chaine (enleve les espaces au debut/a la fin et met en minuscules)
static void nettoyerEtMinuscule(const char *src, char *dst, int dstSize) {
    if (dst == NULL || dstSize <= 0) {
        return;
    }
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }

    // Sauter les espaces au debut
    while (*src > 0 && isspace(*src)) {
        src++;
    }

    // Ignorer les espaces a la fin
    int len = strlen(src);
    while (len > 0 && src[len - 1] > 0 && isspace(src[len - 1])) {
        len--;
    }

    // Ne pas depasser la taille du tableau destination
    if (len >= dstSize) {
        len = dstSize - 1;
    }

    // Copier chaque caractere en minuscule
    for (int i = 0; i < len; i++) {
        //l 7rouf l3arbi n5alouhom kima houma
        dst[i] = src[i] > 0 ? tolower(src[i]) : src[i];
    }
    dst[len] = '\0';
}

// Comparer 2 chaines sans tenir compte des espaces autour ni des majuscules/minuscules
int comparerNeutre(const char *a, const char *b) {
    char cleanA[MAX_STR];
    char cleanB[MAX_STR];

    nettoyerEtMinuscule(a, cleanA, sizeof(cleanA));
    nettoyerEtMinuscule(b, cleanB, sizeof(cleanB));

    return strcmp(cleanA, cleanB) == 0;
}

//reassign les id mt3 les tracks aka songs mb3d me tfasa5 les doublons mt3hm 
void reindexIds(SongsNode *tete){
    int id = 1;
    while (tete != NULL){
        tete->song.id = id++;
        tete = tete->next;
    }
}

//l ajout nt3 l8neyet
SongsNode *ajouterSong(SongsNode *head, Song song){
    SongsNode *nouv = malloc(sizeof(SongsNode));
    if (nouv == NULL){
        printf("Erreur de mémoire lors de l'ajout de la chanson.\n");
        return head;
    }

    nouv->song = song;
    nouv->next = NULL;
    
    if(head == NULL){
        nouv->song.id = 1;
        return nouv;
    }
    SongsNode *current = head;
    int cmptr = 1;
    while (current->next != NULL){
        current = current->next;
        cmptr++;
    }
    nouv->song.id = cmptr+1;
    current->next = nouv;
    return head;
}

//liste mt3 l8neyet li fi liste 
void listerSongs(const SongsNode *head){
    if (head == NULL){
        printf("SORRYYYY! Bibliotheque des chansons est Vide:(\n");
        return;
    }

    printf("\n****** BIBLIOTHÈQUE ******\n");
    const SongsNode *current = head;
    while (current != NULL){
        int minutes = current->song.durationSec / 60;
        int secondes = current->song.durationSec % 60;
        printf("#%d | %s - %s | %02d:%02d | %d octets | Écoutes : %d | Fichier : %s\n",
               current->song.id,
               current->song.artist[0] ? current->song.artist : "Artiste inconnu",
               current->song.title[0] ? current->song.title : "Sans titre",
               minutes,
               secondes,
               current->song.fileSizeBytes,
               current->song.playCount,
               current->song.filePath[0] ? current->song.filePath : "(aucun chemin)");
        current = current->next;
    } 
}

//delete les doublons >_<
int clearDoublons(SongsNode **head){
    if (head == NULL || *head == NULL){
        return 0;
    }

    int deleted = 0;
    SongsNode *externe = *head;

    while (externe != NULL){
        SongsNode *prec = externe;
        SongsNode *interne = externe->next;

        while (interne != NULL){
            int sameTitre = comparerNeutre(externe->song.title, interne->song.title);
            int sameArtiste = comparerNeutre(externe->song.artist, interne->song.artist);
            int sameChemin = strcmp(externe->song.filePath, interne->song.filePath) == 0;

            //titre feragh mouch doublon
            if (sameChemin || (externe->song.title[0] && sameTitre && sameArtiste)){
                SongsNode *doublon = interne;
                if (doublon->song.playCount > externe->song.playCount){
                    externe->song.playCount = doublon->song.playCount;
                }
                prec->next = interne->next;
                interne = interne->next;
                free(doublon);
                deleted++;
            } else {
                prec = interne;
                interne = interne->next;
            }
        }
        externe = externe->next;
    }

    if (deleted > 0){
        reindexIds(*head);
    }
    return deleted;
}

//vider l liste lkol o_o
void libererSongs(SongsNode **head) {
    if (head == NULL) {
        return;
    }

    SongsNode *current = *head;
    while (current != NULL) {
        SongsNode *suivant = current->next;
        free(current);
        current = suivant;
    }
    *head = NULL;
}