#include "wwdiy/saved_microgame.h"

#define OBJECT_NAME_BYTES 19
#define ART_NAME_BYTES 19 /* 18 and the NUL, SavedArt.reserved18[0] */

extern "C" {
int IsObjectSlotUsed(SavedMicrogame *, int object);
int CountArtBlocks(SavedMicrogame *, int object, int art);
u16 CountObjectArtBlocks(SavedMicrogame *, int object);
unsigned GetFreeObjectTileCount(SavedMicrogame *);
int CreateMicrogameObject(SavedMicrogame *, int object, int size);
void MI_CpuCopy8(const void *, void *, unsigned bytes);
int IsMicrogameObjectNameTaken(SavedMicrogame *, u8 *name, int object);
void CopyNameWithCyclingSuffix(SavedMicrogame *, u8 *from, u8 *to, int addSuffix);
void MI_CpuFill8(void *, int value, unsigned bytes);
int GetObjectArtFrameCount(SavedMicrogame *, int object, int art);
int CreateObjectAnimation(SavedMicrogame *, int object, int art);
int GetSavedArtRate(SavedObject *, int art);
void SetSavedArtRate(SavedObject *, int art, int rate);
void MIi_CpuCopyFast(const void *, void *, unsigned bytes);
int AppendAnimationFrame(SavedMicrogame *, int object, int art);
}

/* Copies an object of one game to the free slot `to` of another (the import
 * of the game maker): its size, its name with a free suffix letter if the
 * name is taken, and its arts, or with `mask` only the arts it marks. The
 * rules are cleared. Returns 0 when a slot is wrong or the free art blocks
 * do not hold the copy. */
extern "C" int ImportObjectAnimations(SavedMicrogame *dest, SavedMicrogame *source, int from,
                                      int to, u8 *mask) {
    if (!source)
        return 0;
    if (from < 0 || from >= MICROGAME_OBJECTS)
        return 0;
    if (to < 0 || to >= MICROGAME_OBJECTS)
        return 0;
    if (!IsObjectSlotUsed(source, from))
        return 0;
    if (IsObjectSlotUsed(dest, to))
        return 0;
    u16 blocks = 0;
    if (mask) {
        for (int art = 0; art < MICROGAME_ARTS; art++) {
            if (mask[art])
                blocks += CountArtBlocks(source, from, art);
        }
    } else {
        blocks = CountObjectArtBlocks(source, from);
    }
    if (blocks > GetFreeObjectTileCount(dest))
        return 0;
    CreateMicrogameObject(dest, to, GetRecord(source, from)->size);
    u8 *name = GetRecord(source, from)->name;
    unsigned slot = to;
    MI_CpuCopy8(name, GetRecord(dest, slot)->name, OBJECT_NAME_BYTES);
    bool renamed = false;
    for (int tries = 0; tries < MICROGAME_OBJECTS; tries++) {
        if (IsMicrogameObjectNameTaken(dest, GetRecord(dest, slot)->name, to)) {
            CopyNameWithCyclingSuffix(dest, GetRecord(dest, slot)->name,
                                      GetRecord(dest, slot)->name, 1);
            renamed = true;
            break;
        }
    }
    if (renamed) {
        for (int tries = 0; tries < MICROGAME_OBJECTS; tries++) {
            if (IsMicrogameObjectNameTaken(dest, GetRecord(dest, slot)->name, to))
                CopyNameWithCyclingSuffix(dest, GetRecord(dest, slot)->name,
                                          GetRecord(dest, slot)->name, 1);
        }
    }
    MI_CpuFill8((u8 *)dest + GAME_RULES + to * GAME_RULES_PER_OBJECT, 0, GAME_RULES_PER_OBJECT);
    for (int art = 0; art < MICROGAME_ARTS; art++) {
        if (GetObjectArtFrameCount(source, from, art) == 0)
            continue;
        if (mask && !mask[art])
            continue;
        if (!CreateObjectAnimation(dest, to, art))
            continue;
        SetSavedArtRate(GetRecord(dest, to), art, GetSavedArtRate(GetRecord(source, from), art));
        MI_CpuCopy8(GetRecord(source, from)->arts[art].name, GetRecord(dest, to)->arts[art].name,
                    ART_NAME_BYTES);
        int side = GetRecord(source, from)->size;
        side++;
        MIi_CpuCopyFast(source->artBlocks[source->objects[from].arts[art].frameTiles[0]],
                        dest->artBlocks[dest->objects[to].arts[art].frameTiles[0]],
                        (u16)(side * side) * GAME_ART_BLOCK_SIZE);
        for (int frame = 1; frame < GetObjectArtFrameCount(source, from, art); frame++) {
            if (!AppendAnimationFrame(dest, to, art))
                return 0;
            int side = GetRecord(source, from)->size;
            side++;
            MIi_CpuCopyFast(source->artBlocks[source->objects[from].arts[art].frameTiles[frame]],
                            dest->artBlocks[dest->objects[to].arts[art].frameTiles[frame]],
                            (u16)(side * side) * GAME_ART_BLOCK_SIZE);
        }
    }
    return 1;
}
