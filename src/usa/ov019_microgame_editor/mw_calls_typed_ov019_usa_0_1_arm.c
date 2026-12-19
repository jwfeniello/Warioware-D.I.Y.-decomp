/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearFlagAndResetControl ov019_021e7d88_usa_typed
#define JumpObjectMotionForward target_0200e4a4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void JumpObjectMotionForward();

/* Ends the panel transition and closes toolbar control 13 if it is open. */
void ClearFlagAndResetControl(MicrogameEditor *editor)
{
  editor->control.flags &= ~CONTROL_BUSY;
  JumpObjectMotionForward(&editor->controls2AC8[13]);
}
