/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveObjectAnimationFrame main_02030404_usa_RemoveObjectAnimationFrame
#define GetObjectArtFrameCount target_02031458
#define CompactObjectArtBlocks target_02031728
/* NAMES END */
#include "wwdiy/saved_game_view.h"

/* frameCount of an art as a byte of the game; the loop's test compiles
 * differently through the struct. */
#define FRAME_COUNTS (GAME_OBJECT_RECORDS + 0x16) /* objects[0].arts[0].frameCount */
#define ART_FRAME_COUNT(game, object, art)                                                         \
    (*(u8 *)((u8 *)(game) + FRAME_COUNTS + (object) * GAME_OBJECT_RECORD_SIZE +                    \
             (art) * (int)sizeof(SavedArtView)))

extern "C" {
int GetObjectArtFrameCount(SavedGameView *, int object, int art);
void CompactObjectArtBlocks(SavedGameView *);
}

/* Removes one frame of an art: moves the later frames down, then closes the
 * gap in the art blocks (CompactObjectArtBlocks). The last frame left
 * cannot be removed (returns 0). */
extern "C" int RemoveObjectAnimationFrame(SavedGameView *game, int object, int art, int frame) {
    if (frame < 0 || frame >= MICROGAME_ART_FRAMES)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) <= 1)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) <= frame)
        return 0;
    SavedArtView *savedArt = &game->objects[object].arts[art];
    while (frame < ART_FRAME_COUNT(game, object, art) - 1) {
        game->objects[object].arts[art].frameTiles[frame] =
            game->objects[object].arts[art].frameTiles[frame + 1];
        ++frame;
    }
    game->objects[object].arts[art].frameTiles[savedArt->frameCount - 1] = 0;
    --savedArt->frameCount;
    CompactObjectArtBlocks(game);
    return 1;
}
