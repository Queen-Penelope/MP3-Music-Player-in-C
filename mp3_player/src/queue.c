#include <stdio.h>
#include <stdlib.h>
#include "music.h"

//initailize la pile
void pileInitialiser(PlayPile *pile) {
    if (pile == NULL) {
        return;
    }
    pile->top = NULL;
    pile->last = NULL;
    pile->size = 0;
}

//fill la pile
bool pileEnpiler(PlayPile *pile, Song *song) {
    if (pile == NULL || song == NULL) {
        return false;
    }

    PileNode *nouveau = malloc(sizeof(PileNode));
    if (nouveau == NULL) {
        printf("Erreur de mémoire lors de l'ajout à la playlist.\n");
        return false;
    }

    nouveau->song = song;
    nouveau->next = pile->top;
    pile->top = nouveau;

    if (pile->last == NULL) {
        pile->last = nouveau;
    }

    pile->size++;
    return true;
}

//depile la pile
Song *pileDepiler(PlayPile *pile) {
    if (pile == NULL || pile->top == NULL) {
        printf("La playlist est vide :( NO Song to Launch.\n");
        return NULL;
    }

    PileNode *sommet = pile->top;
    Song *songPtr = sommet->song;

    pile->top = sommet->next;
    if (pile->top == NULL) {
        pile->last = NULL;
    }

    free(sommet);
    pile->size--;
    return songPtr;
}

//emty la pile
void pileVider(PlayPile *pile) {
    if (pile == NULL) {
        return;
    }

    PileNode *current = pile->top;
    while (current != NULL) {
        PileNode *suivant = current->next;
        free(current);
        current = suivant;
    }

    pile->top = NULL;
    pile->last = NULL;
    pile->size = 0;
}

//initailize la file
void fileInitialiser(PlayFile *file) {
    file->first = NULL;
    file->last = NULL;
    file->size = 0;
}

//nzidou fi e5er la file
bool fileEnfiler(PlayFile *file, Song *song) {
    PileNode *nouveau = malloc(sizeof(PileNode));
    if (nouveau == NULL || song == NULL) {
        free(nouveau);
        return false;
    }

    nouveau->song = song;
    nouveau->next = NULL;

    if (file->last == NULL) {
        file->first = nouveau;
    } else {
        file->last->next = nouveau;
    }
    file->last = nouveau;
    file->size++;
    return true;
}

//n5arjou loul wa7ed
Song *fileDefiler(PlayFile *file) {
    if (file->first == NULL) {
        return NULL;
    }

    PileNode *tete = file->first;
    Song *songPtr = tete->song;

    file->first = tete->next;
    if (file->first == NULL) {
        file->last = NULL;
    }

    free(tete);
    file->size--;
    return songPtr;
}

//emty la file
void fileVider(PlayFile *file) {
    while (file->first != NULL) {
        fileDefiler(file);
    }
}