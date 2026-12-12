/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSavedArtFrameBlock main_0202e614_usa_indexed_structs
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef int s32;

/* Returns the first art block (GAME_ART_BLOCKS) of frame `frame` of art
 * `art` of a saved object, or -1 when the art or frame does not exist. */
s32 GetSavedArtFrameBlock(SavedObject *object, s32 art, s32 frame) {
    u8 *shifted;

    if ((art < 0) || (art >= MICROGAME_ARTS)) {
        return -1;
    }
    if ((frame < 0) || (frame >= MICROGAME_ART_FRAMES)) {
        return -1;
    }
    /* The object address plus art * 0x1c, read with the offsets of art 0;
     * &object->arts[art] compiles differently. */
    shifted = (u8 *)object + art * (s32) sizeof(SavedArt);
    if (frame >= (s32) ((SavedObject *)shifted)->arts[0].frameCount) {
        return -1;
    }
    return ((SavedObject *)shifted)->arts[0].frameTiles[frame];
}
