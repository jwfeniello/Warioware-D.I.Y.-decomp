#include "wwdiy/saved_microgame.h"

extern "C" {
int IsObjectSlotUsed(SavedMicrogame *, int object),
    GetObjectArtFrameCount(SavedMicrogame *, int object, int art),
    IsMicrogameObjectNameTaken(SavedMicrogame *, u8 *name, int object),
    CreateMicrogameObject(SavedMicrogame *, int object, int size);
unsigned CountObjectArtBlocks(SavedMicrogame *, int object),
    GetFreeObjectTileCount(SavedMicrogame *);
void CopyNameWithCyclingSuffix(SavedMicrogame *, const u8 *from, u8 *to, int addSuffix),
    MI_CpuFill8(void *, int value, int bytes);
/* newName gives the copy the next free suffix letter; x and y crop the
 * art when the sizes differ. */
int CopyObjectAnimation(SavedMicrogame *, int fromObject, int toObject, int fromArt, int toArt,
                        int newName, int x, int y);
}

/* Copies object `src` to the free slot `dst`: the size, the name with the
 * next free suffix letter, and every art that has frames. The rules are
 * not copied but cleared. Returns 0 when a slot is wrong or the free art
 * blocks do not hold the copy. */
extern "C" int DuplicateMicrogameObject(SavedMicrogame *game, int src, int dst) {
    if (src < 0 || src >= MICROGAME_OBJECTS)
        return 0;
    if (dst < 0 || dst >= MICROGAME_OBJECTS)
        return 0;
    if (!IsObjectSlotUsed(game, src))
        return 0;
    if (IsObjectSlotUsed(game, dst))
        return 0;
    unsigned blocks = CountObjectArtBlocks(game, src);
    if (blocks > GetFreeObjectTileCount(game))
        return 0;
    /* &game->objects[src] in two steps: the plain form swaps two registers. */
    const SavedObject *source = (const SavedObject *)(src * GAME_OBJECT_RECORD_SIZE);
    source = (const SavedObject *)((u8 *)game->objects + (int)source);
    CreateMicrogameObject(game, dst, source->size);
    CopyNameWithCyclingSuffix(game, source->name, GetObject(game, dst)->name, 1);
    for (int i = 0; i < MICROGAME_OBJECTS; i++) {
        if (!IsMicrogameObjectNameTaken(game, GetObject(game, dst)->name, dst))
            break;
        CopyNameWithCyclingSuffix(game, GetRecord(game, dst)->name, GetRecord(game, dst)->name,
                                  1);
    }
    MI_CpuFill8((u8 *)game + GAME_RULES + dst * GAME_RULES_PER_OBJECT, 0, GAME_RULES_PER_OBJECT);
    for (int art = 0; art < MICROGAME_ARTS; art++) {
        if (GetObjectArtFrameCount(game, src, art))
            CopyObjectAnimation(game, src, dst, art, art, 0, 0, 0);
    }
    return 1;
}
