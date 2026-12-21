#include "wwdiy/microgame_engine.h"

/* The number of frames of art `art` of a saved object, 0-4. */
u8 GetSavedArtFrameCount(SavedObject *object, int art) {
    if ((art >= 0) && (art < MICROGAME_ARTS)) {
        return object->arts[art].frameCount;
    }
    return 0;
}

/* The speed of art `art`, an index into gAnimationFrameTimes. */
u8 GetSavedArtRate(SavedObject *object, int art) {
    if ((art >= 0) && (art < MICROGAME_ARTS)) {
        return object->arts[art].rate;
    }
    return 0;
}
