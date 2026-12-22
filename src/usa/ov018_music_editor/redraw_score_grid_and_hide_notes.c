typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"

CopyTilemapRectangle();
extern s32 gMainBg1;

/* Copies the score background (images[9] for a melodic track, images[10]
 * for the rhythm track) into the tilemap gMainBg1, then clears bit 0
 * of drawFlags of the first 127 note sprites. */
void RedrawScoreGridAndHideNotes(NoteEditor *editor) {
    MusicWidget *sprite;
    s32 i;
    u8 flags;
    void *tiles;

    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
        tiles = &editor->images[9];
    } else {
        tiles = &editor->images[10];
    }
    CopyTilemapRectangle(&gMainBg1, 2, 1, 0x1C, 0x13, tiles, 0, 0);
    i = 0;
    do {
        sprite = &editor->noteSprites[i];
        flags = sprite->drawFlags;
        i += 1;
        sprite->drawFlags = flags & ~1;
    } while (i < 4 * MUSIC_STEPS - 1);
}
