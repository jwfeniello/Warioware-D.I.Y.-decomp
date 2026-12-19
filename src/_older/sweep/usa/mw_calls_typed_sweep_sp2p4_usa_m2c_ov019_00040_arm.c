/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlagAndResetControl ov019_021e7d88_usa_m2c_sweep_sp2p4_byte
#define JumpObjectMotionToForwardEnd target_0200e4a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

 JumpObjectMotionToForwardEnd();

/* Ends the panel transition and closes toolbar control 13 if it is open. */
void ClearFlagAndResetControl(MicrogameEditor *editor) {
    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
    JumpObjectMotionToForwardEnd(&editor->controls2AC8[13]);
}
