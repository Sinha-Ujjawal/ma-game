#include <raylib.h>

// Thirdparty libs
#define NOB_IMPLEMENTATION
#include "nob.h"

#include "game_entity.h"
#include "game_state.h"

int main(void) {
    InitWindow(800, 600, "Hello, from C!");
    SetTargetFPS(60);
    Game_State state = {0};
    init_game_state(&state);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        draw_entities(&state.entities, NULL, NULL);
        EndDrawing();
    }
    CloseWindow();
    free_game_state(&state);
    return 0;
}

#include "game_entity.c"
#include "game_state.c"
