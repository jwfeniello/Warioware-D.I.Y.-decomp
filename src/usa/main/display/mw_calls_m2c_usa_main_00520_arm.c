/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearPointerVector main_0201139c_usa_m2c
#define ConstructSpriteEx2 main_020119c8_usa_m2c
#define RestartSpriteImageAnimation main_02011910_usa_m2c
#define ConstructSprite target_02011718
#define NNS_G2dRestartCellAnimation target_02089b3c
#define MemClear target_020b68d0
#define vtable_CSpriteEx2 target_020c076c
/* NAMES END */
#include "wwdiy/display.h"

void ConstructSprite();
void NNS_G2dRestartCellAnimation();                 /* starts a NitroSystem animation over */
void MemClear();                           /* on a byte of the stack: left by inlined library helpers */
extern int vtable_CSpriteEx2;                /* CSpriteEx2's vtable */

/* Removes all elements of a child list; the storage stays. */
void ClearPointerVector(DisplayChildVector *vector) {
    int tag;
    int size;

    size = vector->size;
    MemClear(&tag, 1);
    vector->size = vector->size - size;
}

/* CSpriteEx2: a CSprite with seven more words; AdvanceWidgetMotion, its TICK,
 * uses them. */
typedef struct DisplaySpriteEx2 {
    DisplaySpriteControl sprite;
    int values[7];                         /* 0x170 */
} DisplaySpriteEx2;

/* SpriteImage.affine (wwdiy/widget.h), in its byte 0x17: draw the image with
 * its scale and rotation. */
#define IMAGE_FLAGS(sprite) ((sprite)->image[0x17])
#define IMAGE_AFFINE 1

/* CSpriteEx2's constructor. */
DisplaySpriteEx2 *ConstructSpriteEx2(DisplaySpriteEx2 *object) {
    ConstructSprite();                     /* (object), still in its register */
    *(int **)object = &vtable_CSpriteEx2;
    object->values[0] = 0;
    object->values[1] = 0;
    object->values[2] = 0;
    object->values[3] = 0;
    object->values[4] = 0;
    object->values[5] = 0;
    object->values[6] = 0;
    IMAGE_FLAGS(&object->sprite) = (IMAGE_FLAGS(&object->sprite) & ~IMAGE_AFFINE) | IMAGE_AFFINE;
    return object;
}

/* Starts a sprite's animation over. */
void RestartSpriteImageAnimation(DisplaySpriteControl *sprite) {
    NNS_G2dRestartCellAnimation(sprite->frameTimer);
}
