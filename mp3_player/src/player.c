#include <stdio.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include "player.h"

//l process mt3 mpg123, -1 ya3ni 7ata chay ma ye5dem
static pid_t audioPid = -1;

//nlanciw mpg123 fi process wa7dou bach l menu yab9a ye5dem >_<
bool demarrerAudio(const char *filePath) {
    arreterAudio();
    fflush(stdout);

    audioPid = fork();
    if (audioPid < 0) {
        printf("Error: Cannot launch the your music audio :(\n");
        return false;
    }

    if (audioPid == 0) {
        //mpg123 ma ymessech el clavier mte3na, sinon yekel les commandes >_<
        setsid();
        //ken l programme yetsakker, l ghneya toskot m3ah
        prctl(PR_SET_PDEATHSIG, SIGKILL);

        int vide = open("/dev/null", O_RDWR);
        if (vide >= 0) {
            dup2(vide, 0);
            dup2(vide, 1);
            dup2(vide, 2);
            close(vide);
        }
        execlp("mpg123", "mpg123", "-q", filePath, (char *)NULL);
        _exit(127);
    }
    return true;
}

//pause o_o
void pauseAudio(void) {
    if (audioPid > 0) {
        kill(audioPid, SIGSTOP);
    }
}

//nkamlou mil blasa li wa9afna fiha
void reprendreAudio(void) {
    if (audioPid > 0) {
        kill(audioPid, SIGCONT);
    }
}

//sakker l sout
void arreterAudio(void) {
    if (audioPid > 0) {
        kill(audioPid, SIGKILL);
        waitpid(audioPid, NULL, 0);
        audioPid = -1;
    }
}

//nchoufou ken l ghneya wfet
int verifierAudio(void) {
    int status;

    if (audioPid <= 0 || waitpid(audioPid, &status, WNOHANG) != audioPid) {
        return 0;
    }
    audioPid = -1;

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return 1;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) == 127) {
        printf("\n there is a missing dependecy mpg123 if you are on a linux distro just put: sudo apt/dnf install mpg123 but if you are on windows IDK\n");
    }
    return -1;
}