#include "wwdiy/microgame_engine.h"

int GetSavedArtRate();
int GetSavedArtFrameBlock();
int GetSavedArtFrameCount();

#define GAME_OBJECT(game, object) (&((SavedObject *)((game) + GAME_OBJECT_RECORDS))[object])
#define DEFAULT_RATE 2

/* The first art block (GAME_ART_BLOCKS) of a frame of an object's art; -1 for
 * an object number out of range. */
int GetObjectFrameTile(u8 *game, int object, int art, int frame) {
    if ((object >= 0) && (object < MICROGAME_OBJECTS)) {
        return GetSavedArtFrameBlock(GAME_OBJECT(game, object), art, frame);
    }
    return -1;
}

/* The speed of an object's art, an index into gAnimationFrameTimes. The third
 * argument here and below is left over; the callee takes two. */
int GetObjectArtRate(u8 *game, int object, int art) {
    if ((object >= 0) && (object < MICROGAME_OBJECTS)) {
        return GetSavedArtRate(GAME_OBJECT(game, object), art, art);
    }
    return DEFAULT_RATE;
}

/* The number of frames of an object's art, 0-4. */
int GetObjectArtFrameCount(u8 *game, int object, int art) {
    if ((object >= 0) && (object < MICROGAME_OBJECTS)) {
        return GetSavedArtFrameCount(GAME_OBJECT(game, object), art, art);
    }
    return 0;
}
