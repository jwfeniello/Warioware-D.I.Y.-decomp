/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindEndOfObjectTiles main_020312bc_usa_FindEndOfObjectTiles
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// The record of the object at `base`: the game plus the byte offset of the
// object (and of the art, to read arts[0] as that art).
#define RECORD(base) ((SavedObject *)((base) + GAME_OBJECT_RECORDS))

// Returns the end of the used art blocks: the highest first block + blocks
// per frame over every frame of every art.
extern "C" int FindEndOfObjectTiles(u8 *game)
{
    int object, art, frame;
    u8 *objectBase, *artBase;
    int frames;
    unsigned high = 0;
    for (object = 0; object < MICROGAME_OBJECTS; object++) {
        objectBase = game + object * GAME_OBJECT_RECORD_SIZE;
        for (art = 0; art < MICROGAME_ARTS; art++) {
            artBase = objectBase + art * (int)sizeof(SavedArt);
            frames = RECORD(artBase)->arts[0].frameCount;
            for (frame = 0; frame < frames; frame++) {
                int side = RECORD(objectBase)->size;
                side++;
                int len = side * side;  // blocks per frame
                len = (u16)len;
                u16 end = RECORD(artBase)->arts[0].frameTiles[frame] + len;
                if (high < end)
                    high = end;
            }
        }
    }
    return high;
}
