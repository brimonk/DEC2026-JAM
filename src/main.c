#define COMMON_IMPLEMENTATION
#include "common.h"

#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

#include "structs.h"
#include "assets.h"

#define TILES_W          16
#define TILES_H          12
#define TILE_SIZE_PX     64 // the images are all 64 px
#define RESOLUTION_W    (TILE_SIZE_PX * TILES_W)
#define RESOLUTION_H    (TILE_SIZE_PX * TILES_H)

#define DEFAULT_PLAYER_VELOCITY 4.0f

static bool engine_run = true;
Font FONT = { 0 };

GameState GAME_STATE_ = { 0 };
GameState *GAME_STATE = &GAME_STATE_;

Vector2 VEC2(f32 x, f32 y)
{
    Vector2 v = { .x = x, .y = y };
    return v;
}

Rectangle RECT(f32 x, f32 y, f32 w, f32 h)
{
    Rectangle rect = {
        .x = x,
        .y = y,
        .width = w,
        .height = h,
    };
    return rect;
}

Color COLOR(u8 r, u8 g, u8 b, u8 a)
{
    Color color = {
        .r = r,
        .g = g,
        .b = b,
        .a = a,
    };
    return color;
}

// Update: updates the game state
void Update(void)
{
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_Q)) {
        engine_run = false;
        return;
    }

    Entity *player = GetEntity(ENTITYKIND_PLAYER);

    f32 vel_dy = 0.0;
    f32 vel_dx = 0.0;

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
        vel_dy -= player->vel_y;
    }

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        vel_dy += player->vel_y;
    }

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        vel_dx -= player->vel_x;
    }

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        vel_dx += player->vel_x;
    }

    if (vel_dy != 0.0f || vel_dx != 0.0f) {
        f32 new_rotation = atan2(vel_dy, vel_dx);
        player->rotation = new_rotation;
    }

    player->pos_x += vel_dx;
    player->pos_y += vel_dy;

    // we need to update and compute the player's hand position, given the player's current rotation

    Entity *player_hand = GetEntity(ENTITYKIND_PLAYERHAND);

    const f32 HAND_LENGTH = 38.0f;

    player_hand->pos_x = HAND_LENGTH * cos(player->rotation + M_PI / 2) + player->pos_x;
    player_hand->pos_y = HAND_LENGTH * sin(player->rotation + M_PI / 2) + player->pos_y;

    // and now that we have the hand position and rotation, we can figure out the sword's position
    // and rotation

    Entity *player_sword = GetEntity(ENTITYKIND_PLAYERSWORD);

    f32 sword_length = player_sword->texture.height;

    player_sword->rotation = player->rotation;
    player_sword->pos_x = player_hand->pos_x + cos(player_sword->rotation) * (sword_length / 2);
    player_sword->pos_y = player_hand->pos_y + sin(player_sword->rotation) * (sword_length / 2);
}

void RenderEntity(i32 entity)
{
    Entity *e = GetEntity(entity);
    assert(e != NULL);

    f32 w = e->texture.width;
    f32 h = e->texture.height;

    Rectangle src = RECT(0, 0, w, h);

    Rectangle dst = RECT(e->pos_x + w / 2, e->pos_y + h / 2, w, h);
    Vector2 origin = VEC2(w / 2, h / 2);

    DrawTexturePro(e->texture, src, dst, origin, (e->rotation + e->asset_rotation) * RAD2DEG, WHITE);
}

// Render: renders the game state
void Render(void)
{
    const double time = GetTime();

    BeginDrawing();

    Color clear_color = BLACK;

    ClearBackground(clear_color);

    // draw all of the entities as we might need them to

    DrawTextEx(FONT, "HELLO WORLD!", VEC2(64, 64), 14, 1.0f, BLACK);

    Tile *floor = GetTile(TILEKIND_WOOD);
    assert(floor != NULL);

    for (i32 i = 0; i < (RESOLUTION_W / TILE_SIZE_PX); i++) {
        for (i32 j = 0; j < (RESOLUTION_H / TILE_SIZE_PX); j++) {
            Rectangle src = RECT(0, 0, floor->texture.width, floor->texture.height);
            Rectangle dst = RECT(i * TILE_SIZE_PX, j * TILE_SIZE_PX, TILE_SIZE_PX, TILE_SIZE_PX);
            DrawTexturePro(floor->texture, src, dst, VEC2(0, 0), 0.0f, WHITE);
        }
    }

    // DrawTexture(floor->texture, 64, 64, WHITE);

    RenderEntity(ENTITYKIND_PLAYER);
    RenderEntity(ENTITYKIND_PLAYERSWORD);
    RenderEntity(ENTITYKIND_PLAYERHAND);

    EndDrawing();
}

void UpdateAndRender()
{
    Update();
    Render();
}

int main(int argc, char **argv)
{
    InitWindow(RESOLUTION_W, RESOLUTION_H, "DECEMBER 2026 JAM");

    FONT = LoadFont("resources/GoogleSans.ttf");
    assert(IsFontValid(FONT));

    A_Load();

    GAME_STATE->entities[ENTITYKIND_PLAYER].pos_x = 128;
    GAME_STATE->entities[ENTITYKIND_PLAYER].pos_y = 128;
    GAME_STATE->entities[ENTITYKIND_PLAYER].vel_x = DEFAULT_PLAYER_VELOCITY;
    GAME_STATE->entities[ENTITYKIND_PLAYER].vel_y = DEFAULT_PLAYER_VELOCITY;

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateAndRender, 0, 1);
#else

    SetTargetFPS(60);  // Set our game to run at 60 frames-per-second
    while (engine_run) {
        if (WindowShouldClose()) {
            engine_run = false;
        }

        UpdateAndRender();
    }
#endif

    CloseWindow();

    A_Release();
}
