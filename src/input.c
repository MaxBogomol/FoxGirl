#include "input.h"

uint8_t keys = 0;
uint8_t oldKeys = 0;
uint8_t pressedKeys = 0;
uint8_t releasedKeys = 0;

void inputTick() {
    oldKeys = keys;
    keys = joypad();
    pressedKeys = keys & ~oldKeys;
    releasedKeys = oldKeys & ~keys;
}