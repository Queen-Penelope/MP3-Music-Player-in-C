#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/select.h>
#include "music.h"
#include "mp3_info.h"
#include "player.h"

typedef enum {
    STATE_STOPPED = 0,
    STATE_PLAYING,
    STATE_PAUSED
} PlaybackState;

static void afficherDraw(const char *cheminDraw) {
    FILE *fichier = fopen(cheminDraw, "r");
    if (fichier == NULL) {
        return;
    }

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        printf("%s", ligne);
    }
    printf("\n");

    fclose(fichier);
}

static int compterSongs(const SongsNode *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

static SongsNode *getSongAt(SongsNode *head, int index) {
    int i = 0;
    while (head != NULL) {
        if (i == index) {
            return head;
        }
        i++;
        head = head->next;
    }
    return NULL;
}

//nlawjou 3al node mta3 el song
static SongsNode *trouverNode(SongsNode *head, const Song *song) {
    while (head != NULL && &head->song != song) {
        head = head->next;
    }
    return head;
}

static void afficherStatutCourant(const Song *courant, int total, PlaybackState state, int enAttente) {
    printf("\n--------------------------------------------------\n");
    if (courant == NULL || total == 0) {
        printf("Aucune piste selectionnee. (Statut: STOPPED)\n");
        printf("--------------------------------------------------\n");
        return;
    }

    const char *etatStr = (state == STATE_PLAYING) ? "PLAYING" :
                          (state == STATE_PAUSED)  ? "PAUSED"  : "STOPPED";
    int mm = courant->durationSec / 60;
    int ss = courant->durationSec % 60;

    printf("Piste [%d/%d] | Etat: %s | File d'attente: %d\n", courant->id, total, etatStr, enAttente);
    printf("Titre : %s - %s [%02d:%02d | Ecoutes: %d]\n",
           courant->artist[0] ? courant->artist : "Artiste inconnu",
           courant->title,
           mm,
           ss,
           courant->playCount);
    printf("--------------------------------------------------\n");
}

static void afficherMenu(void) {
    printf("[l] Lister   | [1..N] Lire #N | [n] Next | [p] Prev | [f N] Ajouter #N a la file\n");
    printf("[u] Pause/Resume | [s] Stop    | [a] Ajouter MP3 | [q] Quitter & Sauver\n");
    printf("> ");
    fflush(stdout);
}

static void lancerLecture(Song *courant, PlaybackState *state) {
    if (courant == NULL) {
        printf("Choisis d'abord une chanson valide.\n");
        return;
    }
    arreterAudio();
    *state = lireSongFile(courant) ? STATE_PLAYING : STATE_STOPPED;
}

//nbadlou el ghneya w n5abiw el 9dima fil pile (historique)
static void changerSong(Song **courant, Song *nouvelle, PlayPile *historique, PlaybackState *state) {
    if (*courant != NULL && *courant != nouvelle) {
        pileEnpiler(historique, *courant);
    }
    *courant = nouvelle;
    lancerLecture(*courant, state);
}

//next: el file d'attente 9bal, sinon el ghneya li ba3dha
static void songSuivante(SongsNode *head, Song **courant, PlayFile *attente, PlayPile *historique, PlaybackState *state) {
    Song *nouvelle = fileDefiler(attente);
    if (nouvelle == NULL) {
        SongsNode *node = trouverNode(head, *courant);
        if (node != NULL && node->next != NULL) {
            nouvelle = &node->next->song;
        } else if (head != NULL) {
            nouvelle = &head->song;
        }
    }
    if (nouvelle != NULL) {
        changerSong(courant, nouvelle, historique, state);
    }
}

//nsan3ou "Artiste - Titre" mil esm el fichier
static void remplirDepuisNom(Song *song) {
    const char *nom = strrchr(song->filePath, '/');
    nom = nom ? nom + 1 : song->filePath;

    char base[MAX_PATH];
    snprintf(base, sizeof(base), "%s", nom);
    char *point = strrchr(base, '.');
    if (point != NULL) {
        *point = '\0';
    }

    char *titre = base;
    char *tiret = strstr(base, " - ");
    if (tiret != NULL) {
        *tiret = '\0';
        titre = tiret + 3;
        if (song->artist[0] == '\0') {
            snprintf(song->artist, MAX_STR, "%.*s", MAX_STR - 1, base);
        }
    }
    if (song->title[0] == '\0') {
        snprintf(song->title, MAX_STR, "%.*s", MAX_STR - 1, titre);
    }
}

//nzidou wa7dhom les mp3 li fil dossier mp3_music
static SongsNode *scannerDossier(SongsNode *head, const char *dossier) {
    DIR *rep = opendir(dossier);
    if (rep == NULL) {
        return head;
    }

    struct dirent *entree;
    while ((entree = readdir(rep)) != NULL) {
        char *ext = strrchr(entree->d_name, '.');
        if (ext == NULL || !comparerNeutre(ext, ".mp3")) {
            continue;
        }

        Song nouvelle;
        memset(&nouvelle, 0, sizeof(Song));
        int longueur = snprintf(nouvelle.filePath, MAX_PATH, "%s/%s", dossier, entree->d_name);
        if (longueur >= MAX_PATH) {
            continue;
        }

        //ken deja mawjouda matzidhech
        SongsNode *node = head;
        while (node != NULL && strcmp(node->song.filePath, nouvelle.filePath) != 0) {
            node = node->next;
        }
        if (node == NULL && inspecterMp3File(&nouvelle)) {
            remplirDepuisNom(&nouvelle);
            head = ajouterSong(head, nouvelle);
        }
    }

    closedir(rep);
    return head;
}

//no9raw star mil clavier
static void lireLigne(char *ligne, int taille) {
    ligne[0] = '\0';
    if (fgets(ligne, taille, stdin) != NULL) {
        ligne[strcspn(ligne, "\n")] = '\0';
    }
}

int main(void) {
    //bla buffer, bach select() ya3ref wa9teh fama ktiba
    setvbuf(stdin, NULL, _IONBF, 0);

    afficherDraw("data/raw.txt");

    SongsNode *bibliotheque = chargerLibrary("data/library.dat");
    bibliotheque = scannerDossier(bibliotheque, "mp3_music");
    clearDoublons(&bibliotheque);
    if (bibliotheque == NULL) {
        printf("Bibliotheque vide au demarrage. Ajoute des pistes ou charge un fichier.\n");
    }

    PlayPile historique;
    PlayFile attente;
    pileInitialiser(&historique);
    fileInitialiser(&attente);

    Song *courant = bibliotheque ? &bibliotheque->song : NULL;
    PlaybackState state = STATE_STOPPED;
    char cmd[64];
    int afficher = 1;

    while (1) {
        int total = compterSongs(bibliotheque);
        if (afficher) {
            afficherStatutCourant(courant, total, state, attente.size);
            afficherMenu();
            afficher = 0;
        }

        //nestanaw commande, w kol thenya nchoufou ken el ghneya wfet
        fd_set lecture;
        FD_ZERO(&lecture);
        FD_SET(0, &lecture);
        struct timeval delai = {1, 0};

        if (select(1, &lecture, NULL, NULL, &delai) <= 0) {
            int fin = verifierAudio();
            if (fin != 0) {
                printf("\n");
                state = STATE_STOPPED;
                if (fin == 1) {
                    songSuivante(bibliotheque, &courant, &attente, &historique, &state);
                }
                afficher = 1;
            }
            continue;
        }

        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            break;
        }
        cmd[strcspn(cmd, "\n")] = '\0';
        afficher = 1;
        int numero;

        if (strcmp(cmd, "q") == 0) {
            break;
        } else if (strcmp(cmd, "l") == 0) {
            listerSongs(bibliotheque);
        } else if (strcmp(cmd, "n") == 0) {
            songSuivante(bibliotheque, &courant, &attente, &historique, &state);
        } else if (strcmp(cmd, "p") == 0) {
            if (historique.size > 0) {
                courant = pileDepiler(&historique);
                lancerLecture(courant, &state);
            } else {
                printf("No songs before.\n");
            }
        } else if (strcmp(cmd, "u") == 0) {
            if (courant == NULL) {
                printf("Aucune chanson active.\n");
            } else if (state == STATE_PLAYING) {
                pauseAudio();
                state = STATE_PAUSED;
                printf("En pause : %s\n", courant->title);
            } else if (state == STATE_PAUSED) {
                reprendreAudio();
                state = STATE_PLAYING;
                printf("Reprise : %s\n", courant->title);
            } else {
                lancerLecture(courant, &state);
            }
        } else if (strcmp(cmd, "s") == 0) {
            arreterAudio();
            state = STATE_STOPPED;
            printf("Lecture arretee.\n");
        } else if (sscanf(cmd, "f %d", &numero) == 1) {
            SongsNode *node = getSongAt(bibliotheque, numero - 1);
            if (node != NULL && fileEnfiler(&attente, &node->song)) {
                printf("new song file added : %s\n", node->song.title);
            } else {
                printf("Numero is worng.\n");
            }
        } else if (strcmp(cmd, "a") == 0) {
            Song nouvelle;
            memset(&nouvelle, 0, sizeof(Song));

            printf("Chemin du fichier (ex: mp3_music/Fire In My Heart.mp3) : ");
            fflush(stdout);
            lireLigne(nouvelle.filePath, MAX_PATH);

            printf("Artiste : ");
            fflush(stdout);
            lireLigne(nouvelle.artist, MAX_STR);

            printf("Titre : ");
            fflush(stdout);
            lireLigne(nouvelle.title, MAX_STR);

            if (!inspecterMp3File(&nouvelle)) {
                printf("No file added! fichier eronnee.\n");
            } else {
                remplirDepuisNom(&nouvelle);
                bibliotheque = ajouterSong(bibliotheque, nouvelle);
                if (clearDoublons(&bibliotheque) > 0) {
                    printf("Song Deja existante dans la bibliotheque.\n");
                }
            }
        } else {
            char *endPtr = NULL;
            int choix = strtol(cmd, &endPtr, 10);
            if (*cmd != '\0' && *endPtr == '\0' && choix >= 1 && choix <= total) {
                changerSong(&courant, &getSongAt(bibliotheque, choix - 1)->song, &historique, &state);
            } else {
                printf("Numero depasse le nombre de vos chansons >-< : %s\n", cmd);
            }
        }
    }

    arreterAudio();
    sauvegarderLibrary("data/library.dat", bibliotheque);
    pileVider(&historique);
    fileVider(&attente);
    libererSongs(&bibliotheque);
    printf("Sauvegarde terminee. A plus !\n");
    return 0;
}