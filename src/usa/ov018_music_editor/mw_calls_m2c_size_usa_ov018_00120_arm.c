/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScoreBackgroundForTrack ov018_021ea350_usa_m2c
#define CopyTilemapCells target_02008f1c
#define gBgLayers target_021a0ad0
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

s32 CopyTilemapCells();
extern u8 gBgLayers[];
extern u8 target_021a0af8[];
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */

/* Copies the score background for the edited track into VRAM: images[3] and
 * [6] for a melodic track, [4] and [7] for the rhythm track. */
void LoadScoreBackgroundForTrack(NoteEditor *editor) {
    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
        CopyTilemapCells(gBgLayers, 0, editor->images[3].data, 0, (s32) editor->images[3].size);
        CopyTilemapCells(target_021a0af8, 0, editor->images[6].data, 0, (s32) editor->images[6].size);
        return;
    }
    CopyTilemapCells(gBgLayers, 0, editor->images[4].data, 0, (s32) editor->images[4].size);
    CopyTilemapCells(target_021a0af8, 0, editor->images[7].data, 0, (s32) editor->images[7].size);
}
