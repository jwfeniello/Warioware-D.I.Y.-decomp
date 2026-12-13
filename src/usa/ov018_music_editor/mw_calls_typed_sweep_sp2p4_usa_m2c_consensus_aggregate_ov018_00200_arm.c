/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCallbackAndClearFlags ov018_021f0e2c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetSoundControlState ov018_021f18f4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetArrangementMode target_021f66a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
void SetArrangementMode(void *, u32);

/* Ends an end-marker drag: clears the callback of `widget`, bit 7 of
 * flags58 and endDragActive. */
void ResetCallbackAndClearFlags(ArrangementScene *scene, MusicWidget *widget) {
    widget->callback = gNoCallback;
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
    scene->endDragActive = 0;
}

/* Ends a bar drag: clears bit 7 of flags58 and barDragActive, clears the
 * callback of `widget` and returns to ARRANGE_NORMAL. */
void ResetSoundControlState(ArrangementScene *scene, MusicWidget *widget) {
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
    scene->barDragActive = 0;
    widget->callback = gNoCallback;
    SetArrangementMode(scene, ARRANGE_NORMAL);
}
