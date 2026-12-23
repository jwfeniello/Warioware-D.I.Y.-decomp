#include "wwdiy/microgame_engine.h"
#include "wwdiy/saved_game_view.h"

extern "C" {
int GetObjectArtFrameCount(SavedGameView *, int object, int art),
    CreateObjectAnimation(SavedGameView *, int object, int art),
    IsObjectAnimationNameTaken(SavedGameView *, char *name, int object, int art),
    AppendAnimationFrame(SavedGameView *, int object, int art);
u8 GetObjectSize(SavedGameView *, int object), GetSavedArtRate(SavedObjectView *, int art);
void SetSavedArtRate(SavedObjectView *, int art, u8 rate),
    CopyNameWithAlternateSuffix(SavedGameView *, char *from, char *to, int addSuffix),
    MIi_CpuCopyFast(u8 *from, u8 *to, unsigned bytes);
}

/* Changes nothing but the registers: without it two of them are swapped. */
#pragma always_inline on
static inline int SameSlot(int object) { return object; }

/* Copies an art from one game to another (the import and the undo copies
 * of the editors, probably): makes art `toArt` of object `to`, takes over
 * the name (with another suffix letter if it is taken), the rate and the
 * pixels of every frame. Both objects must have the same size; otherwise
 * only the name and the rate are copied and 0 is returned.
 * The name test reads the new name from `source` at the target's place,
 * not from `dest` (so does the retail code); right only when the two games
 * hold the same name there. */
extern "C" int ImportObjectArt(SavedGameView *dest, SavedGameView *source, int from, int to,
                               int fromArt, int toArt) {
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
    CopyNameWithAlternateSuffix(dest, source->objects[from].arts[fromArt].name,
                                dest->objects[to].arts[toArt].name, 0);
    for (int tries = 0; tries < MICROGAME_ARTS; ++tries) {
        if (IsObjectAnimationNameTaken(dest, source->objects[SameSlot(to)].arts[toArt].name, to,
                                       toArt))
            CopyNameWithAlternateSuffix(dest, source->objects[to].arts[toArt].name,
                                        dest->objects[to].arts[toArt].name, 1);
    }
    int sourceSize = GetObjectSize(source, from), destSize = GetObjectSize(dest, to);
    SetSavedArtRate(&dest->objects[to], toArt, GetSavedArtRate(&source->objects[from], fromArt));
    if (sourceSize != destSize)
        return 0;
    int side = source->objects[from].size + 1;
    MIi_CpuCopyFast(source->artBlocks[source->objects[from].arts[fromArt].frameTiles[0]],
                    dest->artBlocks[dest->objects[to].arts[toArt].frameTiles[0]],
                    (u16)(side * (source->objects[from].size + 1)) * GAME_ART_BLOCK_SIZE);
    for (int frame = 1; frame < source->objects[from].arts[fromArt].frameCount; ++frame) {
        if (!AppendAnimationFrame(dest, to, toArt))
            return 0;
        int side = source->objects[from].size + 1;
        MIi_CpuCopyFast(source->artBlocks[source->objects[from].arts[fromArt].frameTiles[frame]],
                        dest->artBlocks[dest->objects[to].arts[toArt].frameTiles[frame]],
                        (u16)(side * side) * GAME_ART_BLOCK_SIZE);
    }
    return 1;
}
