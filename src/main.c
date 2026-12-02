#define COMMON_IMPLEMENTATION
#include "common.h"

#include "raylib.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

#include "structs.h"

static bool engine_run = true;
Font FONT = { 0 };

Vector2 VEC2(f32 x, f32 y)
{
    Vector2 v = { .x = x, .y = y };
    return v;
}

void UpdateDrawFrame()
{
    const double time = GetTime();

    BeginDrawing();

    ClearBackground((Color){
        .r = (unsigned char)((sin(time * M_PI * .25) + 1)/2 * 0xff),
        .g = (unsigned char)((sin((time + M_PI) * M_PI * .25) + 1)/2 * 0xff),
        .b = (unsigned char)((sin((time + M_PI/2) * M_PI * .25) + 1)/2 * 0xff),
        .a = 255
    });

    // draw all of the entities as we might need them to

    DrawTextEx(FONT, "HELLO WORLD!", VEC2(64, 64), 14, 1.0f, BLACK);

    EndDrawing();
}

int main(int argc, char **argv)
{
    InitWindow(1280, 720, "DECEMBER 2026 JAM");

    FONT = LoadFont("resources/GoogleSans.ttf");
    assert(IsFontValid(FONT));

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else

    SetTargetFPS(60);  // Set our game to run at 60 frames-per-second
    while (engine_run) {
        if (WindowShouldClose() || IsKeyPressed(KEY_ESCAPE)) {
            engine_run = false;
        }

        UpdateDrawFrame();
    }
#endif

    CloseWindow();
}
