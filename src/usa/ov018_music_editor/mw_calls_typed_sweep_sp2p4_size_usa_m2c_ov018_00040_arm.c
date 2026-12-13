/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawScoreGridAndHideNotes ov018_021e6fd4_usa_m2c_sweep_sp2p4_natural_s
#define gMainBg1 target_021a0ae4
#define CopyTilemapRectangle target_0200906c
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

CopyTilemapRectangle();
extern s32 gMainBg1;
extern s32 gMusicEditTrack;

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
