#include "game_entity.h"

void reset_entities(Entities *store) {
    entity_reset(&store->ents, __count_Entity_Kind);
}

void free_entities(Entities *store) {
    free(store->ents.items);
    free(store->indices.items);
    memset(store, 0, sizeof(Entities));
}

Entity_Index create_entity(Entities *store, Entity_Kind kind) {
    Entity_Index ret = {0};
    ret.kind = kind;
    entity_create(&store->ents, kind, &ret.value);
    da_append(&store->indices, ret);
    return ret;
}

Entity *get_entity(Entities *store, Entity_Index index) {
    Entity *ret = NULL;
    entity_get(&store->ents, index.value, ret);
    return ret;
}

void delete_entity(Entities *store, Entity_Index index) {
    entity_delete(&store->ents, index.value);
}

u32 partition_array(void *arr, u32 count, u32 size, b32 (*predicate)(const void *val, void *ctx), void *ctx) {
    if (count == 0 || arr == NULL) return 0;

    unsigned char *bytes = (unsigned char *)arr;
    s64 low = 0;
    s64 high = (s64)count - 1;

    // Fast static stack buffer to avoid VLA vulnerabilities while keeping memcpy SIMD speed
    unsigned char stack_temp[128];
    unsigned char *temp = stack_temp;

    // Allocate heap backup memory ONLY if struct/element size is monstrously large
    if (size > sizeof(stack_temp)) {
        temp = (unsigned char *)malloc(size); // Or your own engine allocator
    }

    while (low < high) {
        // Find the first element from the left that FAILS the predicate
        while (low < high && predicate(bytes + (low * size), ctx)) {
            low++;
        }
        // Find the first element from the right that PASSES the predicate
        while (low < high && !predicate(bytes + (high * size), ctx)) {
            high--;
        }

        if (low < high) {
            // High speed SIMD blocks executed here
            memcpy(temp                  , bytes + (low * size)  , size);
            memcpy(bytes + (low * size)  , bytes + (high * size) , size);
            memcpy(bytes + (high * size) , temp                  , size);

            low++;
            high--;
        }
    }

    // Clean up heap backup if it was deployed
    if (temp != stack_temp) {
        free(temp);
    }

    // Return boundary: elements up to (low) pass the predicate
    return (u32)low;
}

b32 entity_is_alive(const void *p, void *ctx) {
    assert(ctx != NULL);
    Entities *store = (Entities*) ctx;
    Entity_Index *idx = (Entity_Index*) p;
    s32 kind = -1;
    entity_get_kind(&store->ents, idx->value, kind);
    return kind != -1;
}

int cmp_entity_pairs_by_lower_hitbox(const void *p, const void *q, void *ctx) {
    assert(ctx != NULL);
    Entities *store = (Entities*) ctx;
    Entity_Index *p_idx = (Entity_Index*) p;
    Entity_Index *q_idx = (Entity_Index*) q;
    Entity *p_ent = get_entity(store, *p_idx);
    Entity *q_ent = get_entity(store, *q_idx);
    return (p_ent->hitbox.y + p_ent->hitbox.height) - (q_ent->hitbox.y + q_ent->hitbox.height);
}

void draw_entities(Entities *store, Draw_Entity_Fn draw_fn, void *ctx) {
    if (draw_fn == NULL) return;
    store->indices.count = partition_array(
            store->indices.items, store->indices.count, sizeof(*store->indices.items), entity_is_alive, store);
    qsort_r(
            store->indices.items, store->indices.count, sizeof(*store->indices.items), cmp_entity_pairs_by_lower_hitbox, store);
    da_foreach(Entity_Index, it, &store->indices) {
        draw_fn(ctx, get_entity(store, *it));
    }
}
