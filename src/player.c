#include "player.h"

#include "input.h"
#include "tiles.h"

#include "../obj/foxgirl_idle.h"
#include "../obj/foxgirl_run.h"
#include "../obj/foxgirl_jump.h"
#include "../obj/foxgirl_fall.h"
#include "../obj/foxgirl_crouch.h"

Player player;

void playerInit(Player* player) {
    player->spriteX = 0; 
    player->spriteY = 0;
    player->spriteIndex = 0;
    player->spriteTick = 0;
    player->spriteFlip = false;
    player->oldState = PLAYER_STATE_IDLE;
    player->state = PLAYER_STATE_IDLE;
    player->x = 0; 
    player->y = 0;
    player->vx = 0; 
    player->vy = 0;
    player->onGround = false;
    player->coyoteTime = 0;
    player->jump = false;
    player->jumpBuffer = 0;
    player->jumpTick = 0;
}

void playerTick(Player* player) {
    player->oldState = player->state;
 
    int16_t x = (player->x >> 5);
    int16_t y = (player->y >> 5);

    if (getTileCollision(x - 4, y + 1) || getTileCollision(x + 3, y + 1)) {
        player->onGround = true;
        player->coyoteTime = 8;
        if (player->state != PLAYER_STATE_IDLE && player->state != PLAYER_STATE_RUN) player->state = PLAYER_STATE_IDLE;
    } else {
        player->onGround = false;
        if (player->state != PLAYER_STATE_JUMP) player->state = PLAYER_STATE_FALL;
    }

    if (!player->onGround && player->coyoteTime > 0) player->coyoteTime--;

    if (keys & J_DOWN) {
        if (player->onGround) {
            player->state = PLAYER_STATE_CROUCH;
        }
    }

    bool friction = true;
    bool moved = false;
    if (keys & J_LEFT) {
        if (player->state != PLAYER_STATE_CROUCH) {
            int8_t accel = player->onGround ? 5 : 2;
            if (player->vx > 0 && player->onGround) accel += 3; 
            player->vx -= accel;
            if (player->vx < -50) player->vx = -50;
            if (player->onGround) player->state = PLAYER_STATE_RUN;
            moved = true;
            friction = false;
        }
        player->spriteFlip = true;
    }
    if (keys & J_RIGHT) {
        if (player->state != PLAYER_STATE_CROUCH) {
            int8_t accel = player->onGround ? 5 : 2;
            if (player->vx < 0 && player->onGround) accel += 3; 
            player->vx += accel;
            if (player->vx > 50) player->vx = 50;
            if (player->onGround) player->state = PLAYER_STATE_RUN;
            moved = true;
            friction = false;
        }
        player->spriteFlip = false;
    }
    if (!moved && player->state == PLAYER_STATE_RUN) {
        player->state = PLAYER_STATE_IDLE;
    }

    if (pressedKeys & J_A) {
        player->jumpBuffer = 10;
    }
    if (player->jumpBuffer > 0) {
        if (player->onGround || player->coyoteTime > 0) {
            player->vy = -140;
            player->jump = true;
            player->jumpBuffer = 0;
            player->coyoteTime = 0;
            player->jumpTick = (keys & J_A) ? 20 : 0;
            player->state = PLAYER_STATE_JUMP;
        }
    }
    if (releasedKeys & J_A) {
        if (player->state == PLAYER_STATE_JUMP) {
            if (player->jumpTick > 0) {
                player->jumpTick = 0;
            }
        }
    }

    if (friction) {
        uint8_t fr = 1;
        if (player->onGround) fr = 4;
        if (player->state == PLAYER_STATE_CROUCH) fr = 6;
        if (player->vx > 0) {
            player->vx -= fr;
            if (player->vx < 0) player->vx = 0; 
        } else if (player->vx < 0) {
            player->vx += fr;
            if (player->vx > 0) player->vx = 0; 
        }
    }

    if (player->jumpBuffer > 0) player->jumpBuffer--;

    if (!player->onGround) {
        player->vy += 7;
        if (player->jumpTick > 0) player->jumpTick--;
        if (player->jump && player->jumpTick == 0 && player->vy < 0) {
            player->vy = (player->vy * 16) >> 5; //*50%
            player->jump = false;
        }
    }

    x = ((player->x + player->vx) >> 5);
    y = (player->y >> 5);

    for (uint8_t i = 0; i < 11; i++) {
        if (getTileCollision(x - 4, y - 11 + i)) {
            int16_t t = ((x) >> 3) << 3;
            player->x = (t + 4 << 5);
            player->vx = 0;
            break;
        }
    }

    for (uint8_t i = 0; i < 11; i++) {
        if (getTileCollision(x + 4, y - 11 + i)) {
            int16_t t = ((x) >> 3) << 3;
            player->x = (t + 4 << 5);
            player->vx = 0;
            break;
        }
    }

    x = (player->x >> 5);
    y = ((player->y + player->vy) >> 5);

    for (uint8_t i = 0; i < 8; i++) {
        if (getTileCollision(x - 4 + i, y)) {
            int16_t t = ((y) >> 3) << 3;
            player->y = (t << 5);
            player->vy = 0;
            break;
        }
    }

    for (uint8_t i = 0; i < 8; i++) {
        if (getTileCollision(x - 4 + i, y - 11)) {
            int16_t t = ((y) >> 3) << 3;
            player->y = (t + 4 << 5);
            player->vy = 0;
            break;
        }
    }

    player->x += player->vx;
    player->y += player->vy;

    if (player->x < ((4) << 5)) {
        player->x = ((4) << 5);
        player->vx = 0;
    }
    if (player->x > ((160 - 4) << 5)) {
        player->x = ((160 - 4) << 5);
        player->vx = 0;
    }

    if (player->y > ((144) << 5)) {
        player->y = ((144) << 5);
        player->vy = 0;
    }
}

void playerSpriteTick(Player* player) {
    bool spriteChange = false;

    if (player->oldState != player->state) {
        player->spriteIndex = 0;
        player->spriteTick = 0;
        if (player->state == PLAYER_STATE_RUN) {
            player->spriteIndex = 1;
        }
        spriteChange = true;
    }

    player->spriteX = (player->x >> 5) + DEVICE_SPRITE_PX_OFFSET_X;
    player->spriteY = (player->y >> 5) + DEVICE_SPRITE_PX_OFFSET_Y - 8;

    switch (player->state) {
        case PLAYER_STATE_IDLE: {
            if (player->spriteTick > 30) {
                player->spriteIndex = (player->spriteIndex + 1) % 2;
                player->spriteTick = 0;
                spriteChange = true;
            }
            player->tiles = foxgirl_idle_tiles;
            player->sprite = foxgirl_idle_metasprites;
            break;
        }
        case PLAYER_STATE_RUN: {
            if (player->spriteTick > 8) {
                player->spriteIndex = (player->spriteIndex + 1) % 4;
                player->spriteTick = 0;
                spriteChange = true;
            }
            player->tiles = foxgirl_run_tiles;
            player->sprite = foxgirl_run_metasprites;
            break;
        }
        case PLAYER_STATE_JUMP: {
            player->spriteIndex = 0;
            if (player->vy > 0) {
                player->spriteIndex = 1;
                spriteChange = true;
            }
            player->tiles = foxgirl_jump_tiles;
            player->sprite = foxgirl_jump_metasprites;
            break;
        }
        case PLAYER_STATE_FALL: {
            player->spriteIndex = 0;
            player->tiles = foxgirl_fall_tiles;
            player->sprite = foxgirl_fall_metasprites;
            break;
        }
        case PLAYER_STATE_CROUCH: {
            if (player->spriteTick > 30) {
                player->spriteIndex = (player->spriteIndex + 1) % 2;
                player->spriteTick = 0;
                spriteChange = true;
            }
            player->tiles = foxgirl_crouch_tiles;
            player->sprite = foxgirl_crouch_metasprites;
            break;
        }
        default: break;
    }
    player->spriteTick++;

    if (spriteChange) set_sprite_data(0, 4, player->tiles + (player->spriteIndex * 64));

    if (player->spriteFlip) {
        move_metasprite_flipx(player->sprite[0], 0, 0, 0, player->spriteX, player->spriteY);
    } else {
        move_metasprite(player->sprite[0], 0, 0, player->spriteX, player->spriteY);
    }
}