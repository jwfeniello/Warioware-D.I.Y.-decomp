/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorGridPosition ov019_021f0494_usa_DragEditorGridPosition
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define GetTouchHistoryEntry target_02005950
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.touchState as bit fields: bit 6 is CONTROL_HELD. */
struct Flags {
  unsigned char low : 6, held : 1, high : 1;
};
extern "C" {
extern u8 gTouchInput[];   /* touch input state */
/* key input: +0 keys held, +0x78 nonzero while keys are read */
extern u8 gKeyInput[];
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ResetEditorIdleTimer(MicrogameEditor *);
}

#define KEY_R 0x100
#define KEY_L 0x200

/* Drag handler of a position: while `area` is held, sets the point kept in
 * areaLeft/areaTop (probably the top-left of the area being placed) to the
 * touch position minus the control's left54/top56 and 32 pixels. While L
 * or R is held the point snaps to the nearest multiple of 8. Resets the
 * idle timer. */
extern "C" void DragEditorGridPosition(MicrogameEditor *editor, EditorControl *area) {
  if (!((Flags *)&area->touchState)->held)
    return;
  int touchIndex = area->touchIndex;
  {
    int offset = area->left54;
    int coord = GetTouchHistoryEntry(gTouchInput, touchIndex)[0];
    editor->areaLeft = coord - offset - 32;
  }
  {
    int offset = area->top56;
    int coord = GetTouchHistoryEntry(gTouchInput, touchIndex)[1];
    editor->areaTop = coord - offset - 32;
  }
  if ((gKeyInput[0x78] ? *(int *)gKeyInput : 0) & (KEY_L | KEY_R)) {
    editor->areaLeft = (editor->areaLeft + 4) & ~7;
    editor->areaTop = (editor->areaTop + 4) & ~7;
  }
  ResetEditorIdleTimer(editor);
}
