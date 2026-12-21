typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void JumpObjectMotionToForwardEnd();

/* Ends the panel transition and closes toolbar control 13 if it is open. */
void ClearFlagAndResetControl(MicrogameEditor *editor)
{
  editor->control.flags &= ~CONTROL_BUSY;
  JumpObjectMotionToForwardEnd(&editor->controls2AC8[13]);
}
