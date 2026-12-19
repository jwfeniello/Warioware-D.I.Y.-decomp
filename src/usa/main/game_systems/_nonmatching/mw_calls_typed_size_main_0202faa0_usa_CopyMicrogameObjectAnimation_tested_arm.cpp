/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ImportObjectArt main_0202faa0_usa_CopyMicrogameObjectAnimation
#define GetObjectSize target_02030fec
#define CopyNameWithAlternateSuffix target_02031a70
#define MIi_CpuCopyFast target_020955c4
#define GetObjectArtFrameCount target_02031458
#define CreateObjectAnimation target_0202ed94
#define IsObjectAnimationNameTaken target_020318e8
#define AppendAnimationFrame target_0202eed8
#define GetSavedArtRate target_0202e5f0
#define SetSavedArtRate target_0202e5d4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

/* The records are reached through byte offsets into the game: with
 * &objects[o].arts[a] the compiler orders the address sums differently. */
#define ART_SIZE ((int)sizeof(SavedArt))
#define ART_FRAME_COUNT (GAME_OBJECT_RECORDS + 0x16) /* objects[0].arts[0].frameCount */
#define ART_FRAME_TILES (GAME_OBJECT_RECORDS + 0x17) /* .frameTiles */
#define ART_NAME (GAME_OBJECT_RECORDS + 0x1b)        /* .name */
WWDIY_CHECK(CheckArtName, 0x15 + OFFSET_OF(SavedArt, name) == 0x1b);
#define ART_BLOCKS(game, block) ((game) + GAME_ART_BLOCKS + (block) * GAME_ART_BLOCK_SIZE)

extern "C" {
int GetObjectArtFrameCount(u8 *game, int object, int art),
    CreateObjectAnimation(u8 *game, int object, int art),
    IsObjectAnimationNameTaken(u8 *game, u8 *name, int object, int art),
    AppendAnimationFrame(u8 *game, int object, int art);
u8 GetObjectSize(u8 *game, int object), GetSavedArtRate(u8 *record, int art);
void SetSavedArtRate(u8 *record, int art, u8 rate),
    CopyNameWithAlternateSuffix(u8 *game, u8 *from, u8 *to, int addSuffix),
    MIi_CpuCopyFast(u8 *from, u8 *to, unsigned bytes);
}

/* Copies an art from one game to another (the import and the undo copies
 * of the editors, probably): makes art `toArt` of object `to`, takes over
 * the name (with another suffix letter if it is taken), the rate and the
 * pixels of every frame. Both objects must have the same size; otherwise
 * only the name and the rate are copied and 0 is returned.
 * The name test reads the new name from `source` at the target's offset,
 * not from `dest` (so does the retail code); right only when the two games
 * hold the same name there. */
extern "C" int ImportObjectArt(u8 *dest, u8 *source, int from, int to, int fromArt,
                                            int toArt) {
    if (!source)
        return 0;
    if (from < 0 || from >= MICROGAME_OBJECTS)
        return 0;
    if (to < 0 || to >= MICROGAME_OBJECTS)
        return 0;
    if (fromArt < 0 || fromArt >= MICROGAME_ARTS)
        return 0;
    if (toArt < 0 || toArt >= MICROGAME_ARTS)
        return 0;
    if (!GetObjectArtFrameCount(source, from, fromArt))
        return 0;
    if (!CreateObjectAnimation(dest, to, toArt))
        return 0;
    int fromObject = from * GAME_OBJECT_RECORD_SIZE, toObject = to * GAME_OBJECT_RECORD_SIZE,
        toOffset = toArt * ART_SIZE, fromOffset = fromArt * ART_SIZE;
    CopyNameWithAlternateSuffix(dest, source + ART_NAME + fromObject + fromOffset,
                                dest + ART_NAME + toObject + toOffset, 0);
    {
        int tries = 0;
        if (tries < MICROGAME_ARTS) {
            do {
                if (IsObjectAnimationNameTaken(dest, source + ART_NAME + toObject + toOffset, to,
                                               toArt))
                    CopyNameWithAlternateSuffix(dest, source + ART_NAME + toObject + toOffset,
                                                dest + ART_NAME + toObject + toOffset, 1);
                ++tries;
            } while (tries < MICROGAME_ARTS);
        }
    }
    int sourceSize = GetObjectSize(source, from), destSize = GetObjectSize(dest, to);
    SetSavedArtRate(dest + GAME_OBJECT_RECORDS + toObject, toArt,
                    GetSavedArtRate(source + GAME_OBJECT_RECORDS + fromObject, fromArt));
    if (sourceSize != destSize)
        return 0;
    int side = source[GAME_OBJECT_RECORDS + fromObject] + 1;
    MIi_CpuCopyFast(ART_BLOCKS(source, source[fromObject + fromOffset + ART_FRAME_TILES]),
              ART_BLOCKS(dest, dest[toObject + toOffset + ART_FRAME_TILES]),
              (u16)(side * side) * GAME_ART_BLOCK_SIZE);
    for (int frame = 1; frame < source[fromObject + fromOffset + ART_FRAME_COUNT]; ++frame) {
        if (!AppendAnimationFrame(dest, to, toArt))
            return 0;
        int side = source[fromObject + GAME_OBJECT_RECORDS] + 1;
        MIi_CpuCopyFast(ART_BLOCKS(source, source[fromObject + fromOffset + frame + ART_FRAME_TILES]),
                  ART_BLOCKS(dest, dest[toObject + toOffset + frame + ART_FRAME_TILES]),
                  (u16)(side * side) * GAME_ART_BLOCK_SIZE);
    }
    return 1;
}
