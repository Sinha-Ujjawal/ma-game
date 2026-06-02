#include <stdlib.h>

void init_game_state(Game_State *state) {
    memset(state, 0, sizeof(Game_State));
}

void free_game_state(Game_State *state) {
    free_entities(&state->entities);
    memset(state, 0, sizeof(Game_State));
}
