#include "common.h"
#include "structs.h"

extern GameState *GAME_STATE;

Entity *GetEntity(i32 entity)
{
    return &GAME_STATE->entities[entity];
}
