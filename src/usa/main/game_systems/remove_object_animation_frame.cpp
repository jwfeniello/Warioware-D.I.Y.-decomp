#include "wwdiy/saved_microgame.h"

extern "C" {
int GetObjectArtFrameCount(SavedMicrogame *, int object, int art);
void CompactObjectArtBlocks(SavedMicrogame *);
}

/* Removes one frame of an art: moves the later frames down, then closes the
 * gap in the art blocks (CompactObjectArtBlocks). The last frame left
 * cannot be removed (returns 0). */
extern "C" int RemoveObjectAnimationFrame(SavedMicrogame *game, int object, int art, int frame) {
    if (frame < 0 || frame >= MICROGAME_ART_FRAMES)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) <= 1)
        return 0;
    if (GetObjectArtFrameCount(game, object, art) <= frame)
        return 0;
    while (frame < game->objects[object].arts[art].frameCount - 1) {
        GAME_ART(game)->objects[object].arts[art].frameTiles[frame] =
            GAME_ART(game)->objects[object].arts[art].frameTiles[frame + 1];
        ++frame;
    }
    game->objects[object]
        .arts[art]
        .frameTiles[GAME_ART(game)->objects[object].arts[art].frameCount - 1] = 0;
    --GAME_ART(game)->objects[object].arts[art].frameCount;
    CompactObjectArtBlocks(game);
    return 1;
}
