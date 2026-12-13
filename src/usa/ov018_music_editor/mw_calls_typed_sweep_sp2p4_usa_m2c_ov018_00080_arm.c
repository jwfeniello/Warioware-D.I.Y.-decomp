/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionScrollWidget_021e9894 ov018_021e9894_usa_m2c_sweep_sp2p4_natural
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlOffsetX target_0200f520
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 SetControlPositionAndRefresh();
 SetControlOffsetX();
extern s16 target_02208998[]; /* layout table; 0x42 and 0x44 hold the x and y used here */

/* Places selection panel button widgets314C[9] at its layout position,
 * offsets it by 32 px in x and clears bit 0 of its motionFlags. */
void PositionScrollWidget_021e9894(NoteEditor *editor) {
    SetControlPositionAndRefresh(&editor->widgets314C[9], target_02208998[0x42 / 2], target_02208998[0x44 / 2]);
    SetControlOffsetX(&editor->widgets314C[9], 0x20);
    editor->widgets314C[9].motionFlags = (u8) (editor->widgets314C[9].motionFlags & ~1);
}
