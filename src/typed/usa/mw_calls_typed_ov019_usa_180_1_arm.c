/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorStageControls ov019_022011e0_usa_typed
#define LoadEditorBufferedTilemap target_021f825c
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void SetAnimationActive();
extern void LoadEditorBufferedTilemap();

/* Deactivates sceneControlC84, clears CONTROL_ENABLED on toolbar controls
 * 3 and 9-14, sets halfWidth/halfHeight of areaControl to (128, 96), then
 * reloads the buffered tilemap, with tile graphic 0 when `drawGraphic` is
 * set (LoadEditorBufferedTilemap). */
void ResetEditorStageControls(MicrogameEditor *editor, int drawGraphic)
{
  SetAnimationActive(&editor->sceneControlC84, 0);
  editor->controls2AC8[3].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[9].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[11].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[12].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[13].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[14].inputFlags &= ~CONTROL_ENABLED;
  editor->controls2AC8[10].inputFlags &= ~CONTROL_ENABLED;
  editor->areaControl.halfWidth = 128;
  editor->areaControl.halfHeight = 96;
  LoadEditorBufferedTilemap((int)editor, drawGraphic);
}
