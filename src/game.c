#include "game.h"

#include <gb/gb.h>
#include <gb/cgb.h>

#include "../obj/foxgirl_idle.h"
#include "../obj/test.h"

#include "input.h"
#include "tiles.h"
#include "player.h"

void gameInit() {
    SPRITES_8x16; 

    set_sprite_palette(OAMF_CGB_PAL0, 1, foxgirl_idle_palettes);
    set_sprite_data(0, 4, foxgirl_idle_tiles);

    set_bkg_palette(OAMF_CGB_PAL0, 1, test_palettes);
    set_bkg_data(0, 2, test_tiles);

    set_bkg_tiles(0, 0, 20, 18, tiles);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    playerInit(&player);
}

void gameTick() {
    inputTick();
    playerTick(&player);
    playerSpriteTick(&player);
    vsync();
}