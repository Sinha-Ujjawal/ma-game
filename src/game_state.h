#ifndef GAME_STATE_H_
#define GAME_STATE_H_

#include "game_entity.h"

typedef struct {
    Entities entities;
} Game_State;

void init_game_state(Game_State *state);
void free_game_state(Game_State *state);

#endif // GAME_STATE_H_
