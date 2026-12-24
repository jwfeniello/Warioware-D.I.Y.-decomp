#include "wwdiy/saved_microgame.h"

extern "C" {
int IsObjectSlotUsed(SavedMicrogame *, int object),
    GetObjectArtFrameCount(SavedMicrogame *, int object, int art),
    FindEndOfObjectTiles(SavedMicrogame *);
unsigned GetFreeObjectTileCount(SavedMicrogame *);
void MIi_CpuClearFast(unsigned value, void *, unsigned bytes);
}

/* Adds an empty frame at the end of an object's art: takes the (size + 1)^2
 * art blocks after the last used one, clears them and stores their number
 * in frameTiles. Returns 0 when the object does not exist, the art has four
 * frames already or the art blocks do not suffice. */
extern "C" int AppendAnimationFrame(SavedMicrogame *game, int object, int art) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    if (art < 0 || art >= MICROGAME_ARTS)
        return 0;
    if (!IsObjectSlotUsed(game, object))
        return 0;
    int side = GAME_OBJECT(game, object).size;
    side++;
    u16 blocks = side * side;
    if (GetFreeObjectTileCount(game) < blocks)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) >= MICROGAME_ART_FRAMES)
        return 0;
    int firstBlock = FindEndOfObjectTiles(game);
    SavedObject *record = &game->objects[object];
    record->arts[art].frameTiles[GetObjectArtFrameCount(game, object, art)] = firstBlock;
    MIi_CpuClearFast(0, game->artBlocks[firstBlock], blocks * GAME_ART_BLOCK_SIZE);
    ++GetObject(game, object)->arts[art].frameCount;
    return 1;
}
