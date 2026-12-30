#pragma once

#include <gb/gb.h>

extern uint8_t keys;
extern uint8_t oldKeys;
extern uint8_t pressedKeys;
extern uint8_t releasedKeys;

void inputTick(void);