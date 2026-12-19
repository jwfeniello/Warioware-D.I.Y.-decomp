/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendAnimationFrame main_0202eed8_usa_AppendAnimationFrame
#define GetObjectArtFrameCount target_02031458
#define IsObjectSlotUsed target_02030964
#define FindEndOfObjectTiles target_020312bc
#define GetFreeObjectTileCount target_0203135c
#define MIi_CpuClearFast target_02095568
/* NAMES END */
#include "wwdiy/saved_game_view.h"

/* The cast changes nothing but keeps the compiler from computing the
 * address before the calls. */
#define ART(game, object, art) (*(SavedArtView *)&(&(game)->objects[object])->arts[art])

extern "C" {
int IsObjectSlotUsed(SavedGameView *, int object),
    GetObjectArtFrameCount(SavedGameView *, int object, int art),
    FindEndOfObjectTiles(SavedGameView *);
unsigned GetFreeObjectTileCount(SavedGameView *);
void MIi_CpuClearFast(unsigned value, void *, unsigned bytes);
}

/* Adds an empty frame at the end of an object's art: takes the (size + 1)^2
 * art blocks after the last used one, clears them and stores their number
 * in frameTiles. Returns 0 when the object does not exist, the art has four
 * frames already or the art blocks do not suffice. */
extern "C" int AppendAnimationFrame(SavedGameView *game, int object, int art) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    if (art < 0 || art >= MICROGAME_ARTS)
        return 0;
    if (!IsObjectSlotUsed(game, object))
        return 0;
    u16 blocks = (u16)(((&game->objects[object])->size + 1) *
                       ((unsigned)(&game->objects[object])->size + 1));
    if (GetFreeObjectTileCount(game) < blocks)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) >= MICROGAME_ART_FRAMES)
        return 0;
    int firstBlock = FindEndOfObjectTiles(game);
    ART(game, object, art).frameTiles[GetObjectArtFrameCount(game, object, art)] =
        firstBlock;
    MIi_CpuClearFast(0, (u8 *)game + GAME_ART_BLOCKS + firstBlock * GAME_ART_BLOCK_SIZE,
              blocks * GAME_ART_BLOCK_SIZE);
    ++ART(game, object, art).frameCount;
    return 1;
}
