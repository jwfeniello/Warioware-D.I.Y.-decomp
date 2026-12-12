/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationAndClearSceneFlag_021e9690 ov018_021e9690_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
void UpdateAnimationTimer(void *);

/* Updates the motion timer of `widget`, clears its callbackA4 and clears
 * bit 7 of the editor's flags58. */
void ResetAnimationAndClearSceneFlag_021e9690(NoteEditor *editor, MusicWidget *widget) {
    UpdateAnimationTimer(widget->motion);
    widget->callbackA4 = gNoCallback;
    editor->flags58 = (u8) (editor->flags58 & ~0x80);
}
