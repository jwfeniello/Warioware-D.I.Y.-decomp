/* The art part of a saved microgame as the routines that edit it address it
 * (main 0x0202ea98-0x02030404: CreateMicrogameObject, CreateObjectAnimation,
 * AppendAnimationFrame, DuplicateMicrogameObject, RemoveObjectAnimationFrame).
 *
 * The data is that of wwdiy/microgame.h (GAME_ART_BLOCKS, SavedObject,
 * SavedArt); only the way the bytes are grouped differs. SavedArt starts an
 * art at its rate (object + 0x15). These routines compute addresses from
 * the byte after it, the frame count (object + 0x16), and read names as
 * signed chars, and the compiler keeps those bases in its code, so the same
 * statement written with SavedArt compiles differently. Here an art
 * therefore ends with the rate of the next one.
 *
 * C and C++ compatible; it includes wwdiy/microgame_engine.h. */
#ifndef WWDIY_SAVED_GAME_VIEW_H
#define WWDIY_SAVED_GAME_VIEW_H
#include "wwdiy/microgame_engine.h"

/* SavedArt from its frameCount on. */
typedef struct SavedArtView {
    u8 frameCount;     /* 0-4; 0 = the art does not exist */
    u8 frameTiles[4];  /* first art block of each frame */
    char name[18];     /* "ART" + A-D by default */
    u8 reserved17[4];
    u8 nextRate;       /* the rate of the next art; of the last one, SavedObject.stageOffsetX */
} SavedArtView;

/* SavedObject. */
typedef struct SavedObjectView {
    u8 size;                          /* 0x00 a frame is (size + 1)^2 art blocks */
    u8 used;                          /* 0x01 */
    char name[19];                    /* 0x02 "OBJECT" + a letter by default */
    u8 firstRate;                     /* 0x15 the rate of art 0 */
    SavedArtView arts[MICROGAME_ARTS]; /* 0x16 */
    u8 stageOffsetY;                  /* 0x86 */
    u8 reserved87;
} SavedObjectView;

typedef struct SavedGameView {
    u8 pad0[GAME_ART_BLOCKS];
    u8 artBlocks[GAME_ART_BLOCK_COUNT][GAME_ART_BLOCK_SIZE]; /* 0x3104 */
    SavedObjectView objects[MICROGAME_OBJECTS];              /* 0xb104 */
} SavedGameView;

WWDIY_CHECK(CheckArtViewSize, sizeof(SavedArtView) == sizeof(SavedArt));
WWDIY_CHECK(CheckArtViewCount,
            OFFSET_OF(SavedObjectView, arts) == OFFSET_OF(SavedObject, arts[0].frameCount));
WWDIY_CHECK(CheckArtViewTiles,
            OFFSET_OF(SavedObjectView, arts[0].frameTiles) == OFFSET_OF(SavedObject, arts[0].frameTiles));
WWDIY_CHECK(CheckArtViewName,
            OFFSET_OF(SavedObjectView, arts[0].name) == OFFSET_OF(SavedObject, arts[0].name));
WWDIY_CHECK(CheckArtViewRate,
            OFFSET_OF(SavedObjectView, arts[0].nextRate) == OFFSET_OF(SavedObject, arts[1].rate));
WWDIY_CHECK(CheckObjectViewOffset,
            OFFSET_OF(SavedObjectView, stageOffsetY) == OFFSET_OF(SavedObject, stageOffsetY));
WWDIY_CHECK(CheckObjectViewSize, sizeof(SavedObjectView) == GAME_OBJECT_RECORD_SIZE);
WWDIY_CHECK(CheckGameViewObjects, OFFSET_OF(SavedGameView, objects) == GAME_OBJECT_RECORDS);

#endif
