#include "game.h"

void main(void) {
    gameInit();

    while(1) {
        gameTick();
    }
}