/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadUpperScoreBackground ov018_021ea640_usa_m2c
#define OpenScriptTextWindow ov018_021ebde8_usa_m2c
#define ResetTrackPan ov018_021ebd6c_usa_m2c
#define InitScriptSubobject32BC ov018_021ec014_usa_m2c
#define SndPlayerSetTrackPan target_0208c3d0
#define CopyGraphicsDataToVram target_02008f1c
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define SeekControlAnimationToEnd target_0200e360
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/music_editor.h"

 CopyGraphicsDataToVram();
 SeekControlAnimationToEnd();
 SetControlVisibility();
 SndPlayerSetTrackPan();
extern s32 gBgLayers;
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */

/* Copies the upper score background into VRAM: images[3] for a melodic
 * track, images[4] for the rhythm track. */
void LoadUpperScoreBackground(NoteEditor *editor) {
    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
        CopyGraphicsDataToVram(&gBgLayers, 0, editor->images[3].data, 0, (s32) editor->images[3].size);
        return;
    }
    CopyGraphicsDataToVram(&gBgLayers, 0, editor->images[4].data, 0, (s32) editor->images[4].size);
}

/* Calls SetControlVisibility on widgets44D4[3]. The visibility argument is
 * whatever the caller left in r1: the call is written with one argument
 * because the retail code passes r1 through unchanged. */
void OpenScriptTextWindow(NoteEditor *editor) {
    SetControlVisibility(&editor->widgets44D4[3]);
}

/* Calls SndPlayerSetTrackPan on the sound handle of `track` for all
 * sequence tracks (mask 0xFFFF). Both branches give the same address; the
 * retail code has the rhythm track as a separate case. */
void ResetTrackPan(NoteEditor *editor, s32 track) {
    if (track != MUSIC_RHYTHM_TRACK) {
        SndPlayerSetTrackPan(&editor->trackSounds[track], 0xFFFF);
        return;
    }
    SndPlayerSetTrackPan(&editor->trackSounds[MUSIC_RHYTHM_TRACK], 0xFFFF);
}

/* Seeks the animation of widgets314C[1] to its end. */
void InitScriptSubobject32BC(NoteEditor *editor) {
    SeekControlAnimationToEnd(&editor->widgets314C[1]);
}
