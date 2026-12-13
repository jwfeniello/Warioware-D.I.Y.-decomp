/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMicrogameObjectVelocity itcm_01ffd0e0_usa_range_fields
#define UpdateAttachedObjectPositions target_01ffd420
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void UpdateAttachedObjectPositions(MicrogameRuntime *runtime, int parent, u8 *visited);

/* Moves an active object by its velocity, keeps it within
 * +-MICROGAME_POSITION_LIMIT, and moves the objects attached to it, unless
 * it is attached itself. */
void ApplyMicrogameObjectVelocity(MicrogameRuntime *runtime, int index) {
    int offset;
    u8 *objects;
    MicrogameObject *object;

    objects = (u8 *)runtime->objects;
    offset = index * MICROGAME_OBJECT_SIZE;
    object = (MicrogameObject *)(objects + offset);
    if (object->active == 0) {
        return;
    }
    object->x = object->x + object->velocityX;
    object->y = object->y + object->velocityY;
    if (object->x > MICROGAME_POSITION_LIMIT) {
        object->x = MICROGAME_POSITION_LIMIT;
    }
    if (object->x < -MICROGAME_POSITION_LIMIT) {
        object->x = -MICROGAME_POSITION_LIMIT;
    }
    if (object->y > MICROGAME_POSITION_LIMIT) {
        object->y = MICROGAME_POSITION_LIMIT;
    }
    if (object->y < -MICROGAME_POSITION_LIMIT) {
        object->y = -MICROGAME_POSITION_LIMIT;
    }
    /* Read through the shifted base: object->motion compiles differently. */
    switch (MICROGAME_SHIFTED_OBJECT((u8 *)runtime + offset)->motion) {
    case MOTION_STILL:
    case MOTION_TRAVELLING:
    case MOTION_WANDERING:
    case MOTION_FOLLOWING:
    case MOTION_LOCKED:
        UpdateAttachedObjectPositions(runtime, index, 0);
        return;
    }
    return;
}
