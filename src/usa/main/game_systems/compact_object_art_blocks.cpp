#include "wwdiy/saved_microgame.h"

#define ART_BLOCK_BYTES (GAME_ART_BLOCK_COUNT * GAME_ART_BLOCK_SIZE)

extern "C" {
void *AllocWithFlags(unsigned size, unsigned flags);
void FreeHeapLocked(void *);
void MIi_CpuCopyFast(const void *, void *, unsigned bytes);
}

/* Closes the gaps in a game's art blocks after a picture was deleted: the frames
 * of all arts of all objects are packed from block 0 on and their numbers
 * updated. */
extern "C" void CompactObjectArtBlocks(SavedMicrogame *game) {
    u8(*packed)[GAME_ART_BLOCK_SIZE] =
        (u8(*)[GAME_ART_BLOCK_SIZE])AllocWithFlags(ART_BLOCK_BYTES, 0);
    u8 next = 0;
    for (int object = 0; object < MICROGAME_OBJECTS; object++) {
        for (int art = 0; art < MICROGAME_ARTS; art++) {
            for (int frame = 0; frame < GAME_ART(game)->objects[object].arts[art].frameCount;
                 frame++) {
                int side = GetRecord(game, object)->size;
                side++;
                MIi_CpuCopyFast(
                    GAME_ART(game)->Blocks()[GAME_ART(game)->objects[object].arts[art].frameTiles[frame]],
                    packed[next], (u16)(side * side) * GAME_ART_BLOCK_SIZE);
                GAME_ART(game)->objects[object].arts[art].frameTiles[frame] = next;
                int size = game->objects[object].size;
                size++;
                next += (u16)(size * size);
            }
        }
    }
    MIi_CpuCopyFast(packed, game->artBlocks, ART_BLOCK_BYTES);
    FreeHeapLocked(packed);
}
