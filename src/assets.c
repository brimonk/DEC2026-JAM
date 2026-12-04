#include "assets.h"

extern GameState *GAME_STATE;

static void A_LoadAllTileSprites(void)
{
    struct {
        i32 e;
        char *path;
    } map[TILEKIND_TOTAL] = {
        { TILEKIND_NONE, NULL },
        { TILEKIND_ARROW_CIRCLE, "resources/kenney_scribbledungeons/PNG/Default_64px/arrow_circle.png" },
        { TILEKIND_ARROW_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/arrow_curve.png" },
        { TILEKIND_ARROW_HEAD, "resources/kenney_scribbledungeons/PNG/Default_64px/arrow_head.png" },
        { TILEKIND_ARROW, "resources/kenney_scribbledungeons/PNG/Default_64px/arrow.png" },
        { TILEKIND_BARREL, "resources/kenney_scribbledungeons/PNG/Default_64px/barrel.png" },
        { TILEKIND_BARRELS, "resources/kenney_scribbledungeons/PNG/Default_64px/barrels.png" },
        { TILEKIND_BARRELS_STACKED, "resources/kenney_scribbledungeons/PNG/Default_64px/barrels_stacked.png" },
        { TILEKIND_BED_LUXURIOUS, "resources/kenney_scribbledungeons/PNG/Default_64px/bed_luxurious.png" },
        { TILEKIND_BED, "resources/kenney_scribbledungeons/PNG/Default_64px/bed.png" },
        { TILEKIND_BRIDGE_END, "resources/kenney_scribbledungeons/PNG/Default_64px/bridge_end.png" },
        { TILEKIND_BRIDGE, "resources/kenney_scribbledungeons/PNG/Default_64px/bridge.png" },
        { TILEKIND_CAMPFIRE, "resources/kenney_scribbledungeons/PNG/Default_64px/campfire.png" },
        { TILEKIND_CARPET, "resources/kenney_scribbledungeons/PNG/Default_64px/carpet.png" },
        { TILEKIND_CART, "resources/kenney_scribbledungeons/PNG/Default_64px/cart.png" },
        { TILEKIND_CHAIR, "resources/kenney_scribbledungeons/PNG/Default_64px/chair.png" },
        { TILEKIND_CHEST, "resources/kenney_scribbledungeons/PNG/Default_64px/chest.png" },
        { TILEKIND_COFFIN, "resources/kenney_scribbledungeons/PNG/Default_64px/coffin.png" },
        { TILEKIND_CRATE, "resources/kenney_scribbledungeons/PNG/Default_64px/crate.png" },
        { TILEKIND_CRATE_SMALL, "resources/kenney_scribbledungeons/PNG/Default_64px/crate_small.png" },
        { TILEKIND_DOOR_CLOSED, "resources/kenney_scribbledungeons/PNG/Default_64px/door_closed.png" },
        { TILEKIND_DOOR_OPEN, "resources/kenney_scribbledungeons/PNG/Default_64px/door_open.png" },
        { TILEKIND_DOORWAY, "resources/kenney_scribbledungeons/PNG/Default_64px/doorway.png" },
        { TILEKIND_DRAGON, "resources/kenney_scribbledungeons/PNG/Default_64px/dragon.png" },
        { TILEKIND_FLOOR_ARROW_CIRCLE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_arrow_circle.png" },
        { TILEKIND_FLOOR_ARROW_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_arrow_curve.png" },
        { TILEKIND_FLOOR_ARROW_HEAD, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_arrow_head.png" },
        { TILEKIND_FLOOR_ARROW, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_arrow.png" },
        { TILEKIND_FLOOR_BARREL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_barrel.png" },
        { TILEKIND_FLOOR_BARRELS, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_barrels.png" },
        { TILEKIND_FLOOR_BARRELS_STACKED, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_barrels_stacked.png" },
        { TILEKIND_FLOOR_BED_LUXURIOUS, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_bed_luxurious.png" },
        { TILEKIND_FLOOR_BED, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_bed.png" },
        { TILEKIND_FLOOR_CAMPFIRE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_campfire.png" },
        { TILEKIND_FLOOR_CART, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_cart.png" },
        { TILEKIND_FLOOR_CHAIR, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_chair.png" },
        { TILEKIND_FLOOR_CHEST, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_chest.png" },
        { TILEKIND_FLOOR_COFFIN, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_coffin.png" },
        { TILEKIND_FLOOR_CRATE_SMALL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_crate_small.png" },
        { TILEKIND_FLOOR_DOOR_CLOSED, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_door_closed.png" },
        { TILEKIND_FLOOR_DOOR_OPEN, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_door_open.png" },
        { TILEKIND_FLOOR_DOORWAY, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_doorway.png" },
        { TILEKIND_FLOOR_DRAGON, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_dragon.png" },
        { TILEKIND_FLOOR_INNER_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_inner_diagonal.png" },
        { TILEKIND_FLOOR_INNER_LONG_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_inner_long_diagonal.png" },
        { TILEKIND_FLOOR_INNER_LONG_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_inner_long_round.png" },
        { TILEKIND_FLOOR_INNER_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_inner_round.png" },
        { TILEKIND_FLOOR_PATH_CROSSING, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_path_crossing.png" },
        { TILEKIND_FLOOR_PATH_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_path_curve.png" },
        { TILEKIND_FLOOR_PATH, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_path.png" },
        { TILEKIND_FLOOR_PLANKS, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_planks.png" },
        { TILEKIND_FLOOR_PLANTS, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_plants.png" },
        { TILEKIND_FLOOR_PUDDLE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_puddle.png" },
        { TILEKIND_FLOOR_TABLE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_table.png" },
        { TILEKIND_FLOOR_TRACK_CART, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_track_cart.png" },
        { TILEKIND_FLOOR_TRACK_CROSSING, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_track_crossing.png" },
        { TILEKIND_FLOOR_TRACK_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_track_curve.png" },
        { TILEKIND_FLOOR_TRACK, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_track.png" },
        { TILEKIND_FLOOR_TRAPDOOR_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_trapdoor_round.png" },
        { TILEKIND_FLOOR_TRAPDOOR_SQUARE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_trapdoor_square.png" },
        { TILEKIND_FLOOR_TRAP, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_trap.png" },
        { TILEKIND_FLOOR_TREE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_tree.png" },
        { TILEKIND_FLOOR_WALL_CORNER, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_corner.png" },
        { TILEKIND_FLOOR_WALL_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_curve.png" },
        { TILEKIND_FLOOR_WALL_DAMAGED, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_damaged.png" },
        { TILEKIND_FLOOR_WALL_DEMOLISHED, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_demolished.png" },
        { TILEKIND_FLOOR_WALL_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_diagonal.png" },
        { TILEKIND_FLOOR_WALL_EDGE, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_edge.png" },
        { TILEKIND_FLOOR_WALL_HALF, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_half.png" },
        { TILEKIND_FLOOR_WALL, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall.png" },
        { TILEKIND_FLOOR_WALL_SECRET, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_secret.png" },
        { TILEKIND_FLOOR_WALL_TRAP, "resources/kenney_scribbledungeons/PNG/Default_64px/floor_wall_trap.png" },
        { TILEKIND_GRASS, "resources/kenney_scribbledungeons/PNG/Default_64px/grass.png" },
        { TILEKIND_INNER_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/inner_diagonal.png" },
        { TILEKIND_INNER_LONG_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/inner_long_diagonal.png" },
        { TILEKIND_INNER_LONG_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/inner_long_round.png" },
        { TILEKIND_INNER_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/inner_round.png" },
        { TILEKIND_PATH_CROSSING, "resources/kenney_scribbledungeons/PNG/Default_64px/path_crossing.png" },
        { TILEKIND_PATH_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/path_curve.png" },
        { TILEKIND_PATH, "resources/kenney_scribbledungeons/PNG/Default_64px/path.png" },
        { TILEKIND_PLANKS, "resources/kenney_scribbledungeons/PNG/Default_64px/planks.png" },
        { TILEKIND_PLANTS, "resources/kenney_scribbledungeons/PNG/Default_64px/plants.png" },
        { TILEKIND_PUDDLE, "resources/kenney_scribbledungeons/PNG/Default_64px/puddle.png" },
        { TILEKIND_STAIRS_DOWN_DETAIL, "resources/kenney_scribbledungeons/PNG/Default_64px/stairs_down_detail.png" },
        { TILEKIND_STAIRS_DOWN, "resources/kenney_scribbledungeons/PNG/Default_64px/stairs_down.png" },
        { TILEKIND_TABLE, "resources/kenney_scribbledungeons/PNG/Default_64px/table.png" },
        { TILEKIND_TILE, "resources/kenney_scribbledungeons/PNG/Default_64px/tile.png" },
        { TILEKIND_TILES_CENTER, "resources/kenney_scribbledungeons/PNG/Default_64px/tiles_center.png" },
        { TILEKIND_TILES_CORNER, "resources/kenney_scribbledungeons/PNG/Default_64px/tiles_corner.png" },
        { TILEKIND_TILES_CRACKED, "resources/kenney_scribbledungeons/PNG/Default_64px/tiles_cracked.png" },
        { TILEKIND_TILES_DECORATIVE, "resources/kenney_scribbledungeons/PNG/Default_64px/tiles_decorative.png" },
        { TILEKIND_TILES, "resources/kenney_scribbledungeons/PNG/Default_64px/tiles.png" },
        { TILEKIND_TRACK_CART, "resources/kenney_scribbledungeons/PNG/Default_64px/track_cart.png" },
        { TILEKIND_TRACK_CROSSING, "resources/kenney_scribbledungeons/PNG/Default_64px/track_crossing.png" },
        { TILEKIND_TRACK_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/track_curve.png" },
        { TILEKIND_TRACK, "resources/kenney_scribbledungeons/PNG/Default_64px/track.png" },
        { TILEKIND_TRAP_DOOR, "resources/kenney_scribbledungeons/PNG/Default_64px/trap_door.png" },
        { TILEKIND_TRAPDOOR_ROUND, "resources/kenney_scribbledungeons/PNG/Default_64px/trapdoor_round.png" },
        { TILEKIND_TRAPDOOR_SQUARE, "resources/kenney_scribbledungeons/PNG/Default_64px/trapdoor_square.png" },
        { TILEKIND_TRAP, "resources/kenney_scribbledungeons/PNG/Default_64px/trap.png" },
        { TILEKIND_TREE, "resources/kenney_scribbledungeons/PNG/Default_64px/tree.png" },
        { TILEKIND_WALL_CORNER, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_corner.png" },
        { TILEKIND_WALL_CURVE, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_curve.png" },
        { TILEKIND_WALL_DAMAGED, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_damaged.png" },
        { TILEKIND_WALL_DEMOLISHED, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_demolished.png" },
        { TILEKIND_WALL_DIAGONAL, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_diagonal.png" },
        { TILEKIND_WALL_EDGE, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_edge.png" },
        { TILEKIND_WALL_HALF, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_half.png" },
        { TILEKIND_WALL, "resources/kenney_scribbledungeons/PNG/Default_64px/wall.png" },
        { TILEKIND_WALL_SECRET, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_secret.png" },
        { TILEKIND_WALL_TRAP, "resources/kenney_scribbledungeons/PNG/Default_64px/wall_trap.png" },
        { TILEKIND_WATER, "resources/kenney_scribbledungeons/PNG/Default_64px/water.png" },
        { TILEKIND_WOOD, "resources/kenney_scribbledungeons/PNG/Default_64px/wood.png" },
    };

    for (i32 i = 0; i < ARRSIZE(map); i++) {
        if (map[i].path == NULL) {
            continue;
        }

        Image curr_img = LoadImage(map[i].path);

        GAME_STATE->tiles[i].path = map[i].path;
        GAME_STATE->tiles[i].img = curr_img;
        GAME_STATE->tiles[i].texture = LoadTextureFromImage(curr_img);

        assert(IsTextureValid(GAME_STATE->tiles[i].texture));
    }

    // We manually set flags on various tiles here.
    GAME_STATE->tiles[TILEKIND_WALL_CORNER].flags     |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_CURVE].flags      |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_DAMAGED].flags    |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_DEMOLISHED].flags |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_DIAGONAL].flags   |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_EDGE].flags       |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_HALF].flags       |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL].flags            |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_SECRET].flags     |= TILEFLAG_COLLISION;
    GAME_STATE->tiles[TILEKIND_WALL_TRAP].flags       |= TILEFLAG_COLLISION;
}

static void A_LoadAllEntitySprites(void)
{
    struct {
        i32 e;
        char *path;
    } map[ENTITYKIND_TOTAL] = {
        { ENTITYKIND_NONE, NULL },
        { ENTITYKIND_PLAYER, "resources/kenney_scribbledungeons/PNG/Default_64px/Characters/green_character.png" },
        { ENTITYKIND_PLAYERHAND, "resources/kenney_scribbledungeons/PNG/Default_64px/Characters/green_hand.png" },
        { ENTITYKIND_PLAYERSWORD, "resources/kenney_scribbledungeons/PNG/Default_64px/Items/weapon_longsword.png" },
    };

    for (i32 i = 0; i < ARRSIZE(map); i++) {
        if (map[i].path == NULL) {
            continue;
        }

        Image curr_img = LoadImage(map[i].path);

        GAME_STATE->entities[i].path = map[i].path;
        GAME_STATE->entities[i].img = curr_img;
        GAME_STATE->entities[i].texture = LoadTextureFromImage(curr_img);
    }

    // special asset fixes

    // sword needs to face east when the player does
    GAME_STATE->entities[ENTITYKIND_PLAYERSWORD].asset_rotation = (M_PI / 2);
}

static void A_LoadAllAudio(void)
{
}

void A_Load(void)
{
    A_LoadAllTileSprites();
    A_LoadAllEntitySprites();
    A_LoadAllAudio();
}

static void A_ReleaseAllSprites(void)
{
    for (i32 i = 0; i < ARRSIZE(GAME_STATE->tiles); i++) {
        if (GAME_STATE->tiles[i].path) {
            // UnloadTexture(GAME_STATE->tiles[i].texture);
            UnloadImage(GAME_STATE->tiles[i].img);
        }
    }
}

static void A_ReleaseAllAudio(void)
{
}

void A_Release(void)
{
    A_ReleaseAllSprites();
    A_ReleaseAllAudio();
}

Tile *GetTile(i32 kind)
{
    return &GAME_STATE->tiles[kind];
}
