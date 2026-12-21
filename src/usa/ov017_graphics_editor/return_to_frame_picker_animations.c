typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Entry 70 of the callback table: OpenCelImportPicker. */
#define CALLBACK_OPEN_GRID_PANEL 70

extern GraphicsCallback gPaintScreenCallbacks[]; /* the callback table */
extern void SetControlVisibility(GraphicsWidget *, s32);
extern void SetMotionReverse(void *, s32);
extern void MoveDisplayObjectTo(GraphicsWidgetList *, s16, s32, u16, u8);
extern void StartMotionDelay(void *, u16);
extern void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);

/* Press handler of picker button [34] while a frame is picked: goes back
 * to picking an animation. Deactivates the control at 0xC84, sets
 * GRAPHICS_SCENE_BUSY, slides pickerAnimationPanel back to (0, 0) and pickerFramePanel out to
 * (-22, -192), hides the cursor and restarts animation 8 of the scene's
 * control with OpenCelImportPicker as its end callback. */
void ReturnToFramePickerAnimations(GraphicsEditor *editor, GraphicsWidget *button)
{
  ShowButtonStateAndPlaySound(editor, button, 1, 1, 0);
  SetMotionReverse(editor->controlC84, 0);
  editor->controlFlags |= GRAPHICS_SCENE_BUSY;
  MoveDisplayObjectTo(&editor->pickerAnimationPanel, 0, 0, 8, 4);
  MoveDisplayObjectTo(&editor->pickerFramePanel, -22, -192, 8, 4);
  SetControlVisibility(&editor->pickerWidgets[PICKER_CURSOR], 0);
  StartMotionDelay(&editor->vtable38, 8);
  {
      GraphicsCallback callback = gPaintScreenCallbacks[CALLBACK_OPEN_GRID_PANEL];
      callback.thisAdjust -= 0x70;
      editor->animationEndCallback = callback;
  }
}
