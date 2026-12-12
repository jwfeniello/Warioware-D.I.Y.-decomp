/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveCanvasSweepWidgets ov017_021ee58c_usa_ScrollGraphicsEditorCursor
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditTarget target_021a2c94
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Microgame data: 0x88-byte object records at game + 0xB104. Bytes 0x85 and
 * 0x86 of a record are signed and used as the sweep's x and y offset over
 * the background; probably the object's position in it. */
#define GAME_OBJECTS 0xb104
#define OBJECT_RECORD_SIZE 136
#define OBJECT_OFFSET_X 133
#define OBJECT_OFFSET_Y 134

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsEditObject, gGraphicsEditTarget; /* object being edited, enum GraphicsEditTarget */
extern MemberCallbackRecord gNoCallback; /* the empty callback */
void SetControlVisibility(GraphicsWidget *, int);
}

/* Per-frame callback of sweepWidgets[1] during the sweeping canvas clear
 * (set by ActivateGraphicsTool_021e9c0c). Sets the widget's origin: for a
 * whole object, the object's offset while the background is shown, or
 * widgets11018[3]'s origin less (128, 96) while the animation is not
 * playing; (0, 0) otherwise. Places sweepWidgets[0] on screen over the
 * canvas point under sweepWidgets[1] (through the scroll position and
 * zoomScale), then moves sweepWidgets[1] up one line. When its canvas row
 * passes -96 the callback is cleared and both widgets hidden. */
extern "C" void MoveCanvasSweepWidgets(GraphicsEditor *editor) {
  if (editor->subEdit) {
    editor->sweepWidgets[1].originX = 0;
    editor->sweepWidgets[1].originY = 0;
  } else if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT) {
    if (editor->backgroundShown) {
      u8 *obj =
          gSaveManagerHigh.game + GAME_OBJECTS + gGraphicsEditObject * OBJECT_RECORD_SIZE;
      editor->sweepWidgets[1].originX = *(signed char *)(obj + OBJECT_OFFSET_X);
      editor->sweepWidgets[1].originY = *(signed char *)(obj + OBJECT_OFFSET_Y);
    } else if (editor->animationPlaying) {
      editor->sweepWidgets[1].originX = 0;
      editor->sweepWidgets[1].originY = 0;
    } else {
      editor->sweepWidgets[1].originX = editor->widgets11018[3].originX - 128;
      editor->sweepWidgets[1].originY = editor->widgets11018[3].originY - 96;
    }
  } else {
    editor->sweepWidgets[1].originX = 0;
    editor->sweepWidgets[1].originY = 0;
  }
  editor->sweepWidgets[0].x =
      editor->viewX + 128 +
      (editor->zoomScale *
       ((editor->canvasWidth / 2 + (editor->sweepWidgets[1].x - 128)) -
        editor->scrollX)) /
          4096;
  editor->sweepWidgets[0].y =
      editor->viewY + 96 +
      (editor->zoomScale *
       ((editor->canvasHeight / 2 + (editor->sweepWidgets[1].y - 96)) -
        editor->scrollY)) /
          4096;
  editor->sweepWidgets[1].y--;
  if ((short)(editor->sweepWidgets[1].y - (96 - editor->canvasHeight / 2)) >
      -96)
    return;
  *(MemberCallbackRecord *)&editor->sweepWidgets[1].updateCallback = gNoCallback;
  SetControlVisibility(&editor->sweepWidgets[0], 0);
  SetControlVisibility(&editor->sweepWidgets[1], 0);
}
