#ifndef MUSIC_H
#define MUSIC_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_STR 128
#define MAX_PATH 260

typedef enum {
    SONG_OK = 0,
    SONG_DUPLICATE = 1,
    SONG_CORRUPT = 2
} SongStatus;

typedef struct Song {
    int id;
    char title[MAX_STR];
    char artist[MAX_STR];
    char filePath[MAX_PATH];
    int fileSizeBytes;
    int durationSec;
    int playCount;
    SongStatus status;
} Song;

typedef struct SongsNode {
    Song song;
    struct SongsNode *next;
} SongsNode;

typedef struct PileNode {
    Song *song;
    struct PileNode *next;
} PileNode;

typedef struct PlayPile {
    PileNode *top;
    PileNode *last;
    int size;
} PlayPile;

typedef struct PlayFile {
    PileNode *first;
    PileNode *last;
    int size;
} PlayFile;

// Library (linked list)
SongsNode *ajouterSong(SongsNode *head, Song song);
void listerSongs(const SongsNode *head);
int clearDoublons(SongsNode **head);
void libererSongs(SongsNode **head);
int comparerNeutre(const char *a, const char *b);
void reindexIds(SongsNode *tete);

// Play pile (LIFO stack)
void pileInitialiser(PlayPile *pile);
bool pileEnpiler(PlayPile *pile, Song *song);
Song *pileDepiler(PlayPile *pile);
void pileVider(PlayPile *pile);

//file d'attente (FIFO queue), li yod5ol loul yo5rej loul
void fileInitialiser(PlayFile *file);
bool fileEnfiler(PlayFile *file, Song *song);
Song *fileDefiler(PlayFile *file);
void fileVider(PlayFile *file);

// Storage
bool sauvegarderLibrary(const char *path, const SongsNode *head);
SongsNode *chargerLibrary(const char *path);

// Real MP3 inspection & playback
bool inspecterMp3File(Song *song);
bool lireSongFile(Song *song);

#endif