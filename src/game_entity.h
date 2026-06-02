#ifndef GAME_ENTITY_H_
#define GAME_ENTITY_H_

// Thirdparty libs
#include "nob_ext.h"
#include "nob_ilist.h"
#include "nob_entity.h"
#include "num_defs.h"
#include "raylib.h"

typedef enum {
    Hero,
    Enemy,
    __count_Entity_Kind,
} Entity_Kind;

typedef struct {
    Entity_Kind   kind;
    Vector2       position;
    Vector2       velocity;
    Vector2       acceleration;
    Rectangle     hitbox;
} Entity;

typedef struct {
    Entity_Kind kind;
    u64 value;
} Entity_Index;

typedef struct {
    embed_entitities(Entity) ents;
    embed_da(Entity_Index) indices;
} Entities;

void reset_entities(Entities *store);
void free_entities(Entities *store);
Entity_Index create_entity(Entities *store, Entity_Kind kind);
Entity *get_entity(Entities *store, Entity_Index index);
void delete_entity(Entities *store, Entity_Index index);

typedef void (*Draw_Entity_Fn) (void *ctx, Entity *entity);
void draw_entities(Entities *store, Draw_Entity_Fn draw_fn, void *ctx);

#endif // GAME_ENTITY_H_
