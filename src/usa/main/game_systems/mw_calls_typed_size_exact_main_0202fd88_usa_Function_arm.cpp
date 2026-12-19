/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyObjectFrameTiles main_0202fd88_usa_Function
#define GetObjectArtFrameCount target_02031458
#define GetObjectSize target_02030fec
#define GetObjectFrameTileCount target_0203127c
#define MIi_CpuCopyFast target_020955c4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 GetObjectArtFrameCount(u8 *game, s32 object, s32 art);  // frame count
s32 GetObjectSize(u8 *game, s32 object);             // art size n
s32 GetObjectFrameTileCount(u8 *game, s32 object);            // (n + 1)^2 blocks
void MIi_CpuCopyFast(void *src, void *dst, u32 size);
}
// SavedArt.frameTiles[frame] of art `art` of object `object`, read as a byte
// of the game at the combined offset, as generated.
#define FRAME_TILE(game, object, art, frame)                                    \
    ((game + (object) * GAME_OBJECT_RECORD_SIZE + (art) * (s32) sizeof(SavedArt) + \
      (frame))[GAME_OBJECT_RECORDS + OFFSET_OF(SavedObject, arts[0].frameTiles)])

#pragma always_inline on

// Copies the pixels of frame `frame` of art `art` of object `object` from the
// game `src` to the same frame of the game `dst`, each at its own art blocks.
// Both games must have that frame. Returns 1 when copied.
extern "C" s32 CopyObjectFrameTiles(u8 *dst, u8 *src, s32 object, s32 art, s32 frame) {
    s32 size;
    if (src == 0) {
        return 0;
    }
    if (object < 0 || object >= MICROGAME_OBJECTS) {
        return 0;
    }
    if (art < 0 || art >= MICROGAME_ARTS) {
        return 0;
    }
    if (frame < 0 || frame >= MICROGAME_ART_FRAMES) {
        return 0;
    }
    if (GetObjectArtFrameCount(dst, object, art) <= frame) {
        return 0;
    }
    if (GetObjectArtFrameCount(src, object, art) <= frame) {
        return 0;
    }
    GetObjectSize(dst, object);  // result unused
    size = GetObjectFrameTileCount(dst, object) << 7;  // blocks * GAME_ART_BLOCK_SIZE
    {
        u8 from = FRAME_TILE(src, object, art, frame);
        u8 to = FRAME_TILE(dst, object, art, frame);
        MIi_CpuCopyFast(src + GAME_ART_BLOCKS + from * GAME_ART_BLOCK_SIZE,
                  dst + GAME_ART_BLOCKS + to * GAME_ART_BLOCK_SIZE, size);
    }
    return 1;
}
