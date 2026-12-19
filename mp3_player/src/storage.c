#include <stdio.h>
#include <stdlib.h>
#include "music.h"

// Nsauvegardiw el liste lkol fi fichier (data/library.dat) bach matatirch ki nsakrou el programme
bool sauvegarderLibrary(const char *path, const SongsNode *head) {
    if (path == NULL) {
        return false;
    }

    FILE *fichier = fopen(path, "wb");
    if (fichier == NULL) {
        printf("Error lors de l'ouverture du fichier de sauvgardage %s\n", path);
        return false;
    }

    const SongsNode *courant = head;
    while (courant != NULL) {
        // Naktbou ken el struct Song (mouch el pointeur next mta3 el node)
        if (fwrite(&courant->song, sizeof(Song), 1, fichier) != 1) {
            printf("Error in putting the path %s\n", path);
            fclose(fichier);
            return false;
        }
        courant = courant->next;
    }

    fclose(fichier);
    return true;
}

// Nraj3ou les chansons mil fichier data/library.dat w n3awdou nbaniwhoum fi liste chainee
SongsNode *chargerLibrary(const char *path) {
    if (path == NULL) {
        return NULL;
    }

    FILE *fichier = fopen(path, "rb");
    if (fichier == NULL) {
        // Ken el fichier mazelech mawjoud wela feragh, na3tiw NULL w nkammlou 3adi
        return NULL;
    }

    //fichier 9dim wela mkasser => nignorouh
    fseek(fichier, 0, SEEK_END);
    if (ftell(fichier) % sizeof(Song) != 0) {
        printf("%s old file that needs to be recreated!\n", path);
        fclose(fichier);
        return NULL;
    }
    rewind(fichier);

    SongsNode *tete = NULL;
    Song chansonTemp;

    while (fread(&chansonTemp, sizeof(Song), 1, fichier) == 1) {
        tete = ajouterSong(tete, chansonTemp);
    }

    fclose(fichier);
    return tete;
}