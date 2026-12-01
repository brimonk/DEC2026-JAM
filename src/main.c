#define COMMON_IMPLEMENTATION
#include "common.h"

#include "raylib.h"

static bool engine_run = true;

int main(int argc, char **argv)
{
    InitWindow(1280, 720, "DECEMBER 2026 JAM");

    while (engine_run) {
        if (WindowShouldClose() || IsKeyPressed(KEY_ESCAPE)) {
            engine_run = false;
        }

        const double time = GetTime();

        BeginDrawing();

        ClearBackground((Color){
            .r = (unsigned char)((sin(time * M_PI * .25) + 1)/2 * 0xff),
            .g = (unsigned char)((sin((time + M_PI) * M_PI * .25) + 1)/2 * 0xff),
            .b = (unsigned char)((sin((time + M_PI/2) * M_PI * .25) + 1)/2 * 0xff),
            .a = 255
        });

        EndDrawing();
    }

    CloseWindow();
}
