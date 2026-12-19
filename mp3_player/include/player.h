#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

//l sout l 7a9i9i (mpg123)
bool demarrerAudio(const char *filePath);
void pauseAudio(void);
void reprendreAudio(void);
void arreterAudio(void);
int verifierAudio(void); // 0 mazelet te5dem, 1 wfet, -1 mochkla

#endif