/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DuplicateMicrogameObject main_0202f00c_usa_DuplicateMicrogameObject
#define IsObjectSlotUsed target_02030964
#define CopyNameWithCyclingSuffix target_02031964
#define GetObjectArtFrameCount target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define CountObjectArtBlocks target_02031188
#define GetFreeObjectTileCount target_0203135c
#define CreateMicrogameObject target_0202ea98
#define MI_CpuFill8 target_0209561c
#define CopyObjectAnimation target_0202f5e8
/* NAMES END */
#include "wwdiy/saved_game_view.h"

/* &game->objects[object], which compiles differently. */
#define OBJECT_RECORD(game, object)                                                                \
    ((SavedObjectView *)((u8 *)(game) + GAME_OBJECT_RECORDS + (object) * GAME_OBJECT_RECORD_SIZE))

/* The same with a cast of the array, for the address the copy reads twice. */
#define SOURCE_RECORD(game, object) ((SavedObjectView *)(game)->objects + (object))

extern "C" {
int IsObjectSlotUsed(SavedGameView *, int object),
    GetObjectArtFrameCount(SavedGameView *, int object, int art),
    IsMicrogameObjectNameTaken(SavedGameView *, char *name, int object);
unsigned CountObjectArtBlocks(SavedGameView *, int object),
    GetFreeObjectTileCount(SavedGameView *);
void CreateMicrogameObject(SavedGameView *, int object, int size),
    CopyNameWithCyclingSuffix(SavedGameView *, char *from, char *to, int addSuffix),
    MI_CpuFill8(void *, int value, int bytes),
    /* newName gives the copy the next free suffix letter; x and y crop the
     * art when the sizes differ. */
    CopyObjectAnimation(SavedGameView *, int fromObject, int toObject, int fromArt, int toArt,
                        int newName, int x, int y);
}

/* Copies object `src` to the free slot `dst`: the size, the name with the
 * next free suffix letter, and every art that has frames. The rules are
 * not copied but cleared. Returns 0 when a slot is wrong or the free art
 * blocks do not hold the copy. */
extern "C" int DuplicateMicrogameObject(SavedGameView *game, int src, int dst) {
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
    CreateMicrogameObject(game, dst, SOURCE_RECORD(game, src)->size);
    SavedObjectView *copy = game->objects + dst;
    CopyNameWithCyclingSuffix(game, SOURCE_RECORD(game, src)->name, copy->name, 1);
    for (int i = 0; i < MICROGAME_OBJECTS; i++) {
        if (!IsMicrogameObjectNameTaken(game, copy->name, dst))
            break;
        CopyNameWithCyclingSuffix(game, OBJECT_RECORD(game, dst)->name,
                                  OBJECT_RECORD(game, dst)->name, 1);
    }
    MI_CpuFill8((u8 *)game + GAME_RULES + dst * GAME_RULES_PER_OBJECT, 0, GAME_RULES_PER_OBJECT);
    {
        int art = 0;
        if (art < MICROGAME_ARTS) {
            do {
                if (GetObjectArtFrameCount(game, src, art))
                    CopyObjectAnimation(game, src, dst, art, art, 0, 0, 0);
                art++;
            } while (art < MICROGAME_ARTS);
        }
    }
    return 1;
}
