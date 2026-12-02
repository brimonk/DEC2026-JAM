#ifndef STRUCTS_H
#define STRUCTS_H

#include "common.h"

// NOTE We just yeet all of the data structures that we need on top of raylib here.
//
// Nothing super crazy.

typedef struct Dialog {
    char *text;
} Dialog;

typedef struct Animation {
} Animation;

typedef struct Entity {
    i32 id;
    f32 pos_x;
    f32 pos_y;
    i32 animation;
} Entity;

enum {
    ENTITY_NONE,
    ENTITY_PLAYER,
    ENTITY_TOTAL
};

typedef struct GameState {
    Entity entities[ENTITY_TOTAL];
} GameState;

#endif // STRUCTS_H
