#ifndef MP3_INFO_H
#define MP3_INFO_H

#include <stdbool.h>
#include "music.h"

/* Reads real file size (in bytes) and MP3 duration (in seconds) from disk */
bool inspecterMp3File(Song *song);

/* Prints formatted duration (MM:SS) and byte size, and increments play_count */
bool lireSongFile(Song *song);

#endif