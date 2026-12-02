#include "common.h"
#include "structs.h"

static Entity DEFAULT_ENTITIES[ENTITY_TOTAL] = {
    { 0 },
    {
        .id = ENTITY_PLAYER,
        .pos_x = 64,
        .pos_y = 64,
    }
};
