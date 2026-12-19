#include <stdio.h>
#include <sys/stat.h>
#include "mp3_info.h"
#include "player.h"

#define DR_MP3_IMPLEMENTATION
#include "dr_mp3.h"

//Njibou taille mta3 el fichier bil octets
int lireTailleFichier(const char *cheminFichier) {
    struct stat infos;

    if (cheminFichier == NULL) {
        return -1;
    }

    // stat() ta3tina infos 3al fichier mil systeme; ken trajja3 != 0 ya3ni fama mochkla
    if (stat(cheminFichier, &infos) != 0) {
        return -1;
    }

    return infos.st_size;
}

//Nchoufou taille w duree mta3 el MP3 bil secondes
bool inspecterMp3File(Song *song) {
    if (song == NULL) {
        return false;
    }

    //Nchoufou taille mta3 el fichier
    int taille = lireTailleFichier(song->filePath);
    if (taille <= 0) {
        song->fileSizeBytes = 0;
        song->durationSec = 0;
        song->status = SONG_CORRUPT;
        return false;
    }
    song->fileSizeBytes = taille;

    //n7ilou el MP3 bi dr_mp3 bach na3rfou el duree
    drmp3 mp3;
    if (!drmp3_init_file(&mp3, song->filePath, NULL)) {
        song->durationSec = 0;
        song->status = SONG_CORRUPT;
        return false;
    }

    // 3ad et frames (samples) w na9smou 3la sampleRate (frames fi kol thenya)
    int totalFrames = drmp3_get_pcm_frame_count(&mp3);
    int sampleRate = mp3.sampleRate;
    drmp3_uninit(&mp3);

    if (sampleRate == 0 || totalFrames == 0) {
        song->durationSec = 0;
        song->status = SONG_CORRUPT;
        return false;
    }

    song->durationSec = totalFrames / sampleRate;

    if (song->status != SONG_DUPLICATE) {
        song->status = SONG_OK;
    }

    return true;
}

// Na9raw el song, nzidou play_count, w naffichiw el duree + taille
bool lireSongFile(Song *song) {
    if (song == NULL) {
        return false;
    }

    if (!inspecterMp3File(song)) {
        printf("Impossible de lire le fichier MP3 : %s\n", song->filePath);
        return false;
    }

    if (!demarrerAudio(song->filePath)) {
        return false;
    }

    int minutes = song->durationSec / 60;
    int secondes = song->durationSec % 60;
    song->playCount++;

    printf("Lecture : %s - %s [%02d:%02d | %d octets] (lectures : %d)\n",
           song->artist[0] ? song->artist : "Artiste inconnu",
           song->title,
           minutes,
           secondes,
           song->fileSizeBytes,
           song->playCount);
    return true;
}