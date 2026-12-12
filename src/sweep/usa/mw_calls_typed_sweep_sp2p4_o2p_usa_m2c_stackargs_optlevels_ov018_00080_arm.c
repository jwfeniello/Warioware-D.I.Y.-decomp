/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSongPlayback ov018_021e7898_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define UpdatePlayheadSprites target_021eb160
#define MuteSoundChannels target_021ebda8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void InitTempoTiming(void *, s32);
void UpdatePlayheadSprites(void *);
void MuteSoundChannels(void *);

/* Stops playback: clears playState, resets the timing to step 0, resets
 * widgets6214[2] (sets bit 2 of its motionFlags and its imageFC to 1.0),
 * hides widgets5E5C[0], widgets6214[49] and [44]-[48], updates the playhead
 * sprites and mutes the sound channels. */
void StopSongPlayback(NoteEditor *editor) {
    s32 i;

    editor->playState = 0;
    InitTempoTiming(&editor->timing, 0);
    SetEntryAnimation(&editor->widgets6214[2], 0, 0);
    editor->widgets6214[2].motionFlags = (u8) (editor->widgets6214[2].motionFlags | 4);
    SetControlVisibility(&editor->widgets5E5C[0], 0);
    SetControlVisibility(&editor->widgets6214[49], 0);
    UpdatePlayheadSprites(editor);
    i = 0;
    editor->widgets6214[2].imageFC = 0x1000;
    do {
        SetControlVisibility(&editor->widgets6214[i + 44], 0);
        i += 1;
    } while (i < 5);
    MuteSoundChannels(editor);
}
