#define COMMON_IMPLEMENTATION
#include "common.h"

#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

#include "structs.h"
#include "assets.h"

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
    if (IsKeyPressed(KEY_ESCAPE)) {
        engine_run = false;
    }
}

// Render: renders the game state
void Render(void)
{
    const double time = GetTime();

    BeginDrawing();

    Color clear_color = COLOR(
        (unsigned char)((sin(time * M_PI * .25) + 1)/2 * 0xff),
        (unsigned char)((sin((time + M_PI) * M_PI * .25) + 1)/2 * 0xff),
        (unsigned char)((sin((time + M_PI/2) * M_PI * .25) + 1)/2 * 0xff),
        255
    );

    ClearBackground(clear_color);

    // draw all of the entities as we might need them to

    DrawTextEx(FONT, "HELLO WORLD!", VEC2(64, 64), 14, 1.0f, BLACK);

    EndDrawing();
}

void UpdateAndRender()
{
    Update();
    Render();
}

int main(int argc, char **argv)
{
    InitWindow(1280, 720, "DECEMBER 2026 JAM");

    FONT = LoadFont("resources/GoogleSans.ttf");
    assert(IsFontValid(FONT));

    A_Load();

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
