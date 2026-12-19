/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseEditorObjectOrder ov019_021e872c_usa_ResetEditorToolbarSelection
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define gMicrogameEditorCallbacks target_0220b5e0
#define gBgLayers target_021a0ad0
#define ShowButtonStateAndPlaySound target_02037bd4
#define ReleaseImageBuffer target_01ff8364
#define RebuildEditorObjectDrawList target_021fcaf0
#define MoveDisplayObjectTo target_0200f084
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The layout that gives the callback table its type: the scene's own
 * control (Parent) sits at 0x38 = 56, so casting a scene member function
 * to a member of the control adjusts `this` by 56. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
extern u8 gBgLayers[], target_021a0b0c[];  /* main-screen tile layers */
void ShowButtonStateAndPlaySound(MicrogameEditor *, void *, int, int, int), ReleaseImageBuffer(void *),
    RebuildEditorObjectDrawList(MicrogameEditor *), SetControlVisibility(void *, int),
    MoveDisplayObjectTo(void *, int, int, int, int), SetMotionReverse(void *, int),
    FillTilemapRange(u8 *, int);
}

/* Button handler that probably leaves the object-order view (the last step of
 * ApplyEditorObjectOrder): animates the button, releases the 15 object
 * images, rebuilds the object draw list, clears the selected and chosen
 * object, starts a panel transition (CONTROL_BUSY), hides panel21678 and
 * slides it to (0, 0) with callback 100 to run when it arrives, hides
 * panel22F28, deactivates sceneControlC84 and whichever of toolbar
 * controls 28/29 was not pressed, reactivates toolbar controls 0, 1, 4, 5,
 * 23-25 and panel55E8 (3 stays inactive) and clears both main-screen tile
 * layers. */
extern "C" void CloseEditorObjectOrder(MicrogameEditor *editor,
                                            EditorControl *pressed) {
  ShowButtonStateAndPlaySound(editor, pressed, 0, 1, 0);
  for (int i = 0; i < EDITOR_OBJECTS; ++i)
    ReleaseImageBuffer(editor->objectImages[i]);
  RebuildEditorObjectDrawList(editor);
  editor->object = -1;
  editor->chosenObject = -1;
  editor->control.flags |= CONTROL_BUSY;
  SetControlVisibility(&editor->panel21678, 0);
  MoveDisplayObjectTo(&editor->panel21678, 0, 0, 8, 4);
  *(Callback *)&editor->panel21678.onFinish = static_cast<Callback>(gMicrogameEditorCallbacks[100]);
  SetControlVisibility(&editor->panel22F28, 0);
  SetMotionReverse(&editor->sceneControlC84, 0);
  if (pressed == &editor->controls2AC8[28])
    SetMotionReverse(&editor->controls2AC8[29], 0);
  else
    SetMotionReverse(&editor->controls2AC8[28], 0);
  SetMotionReverse(&editor->controls2AC8[0], 1);
  SetMotionReverse(&editor->controls2AC8[1], 1);
  SetMotionReverse(&editor->controls2AC8[4], 1);
  SetMotionReverse(&editor->controls2AC8[5], 1);
  SetMotionReverse(&editor->controls2AC8[3], 0);
  SetMotionReverse(&editor->controls2AC8[23], 1);
  SetMotionReverse(&editor->controls2AC8[24], 1);
  SetMotionReverse(&editor->controls2AC8[25], 1);
  SetMotionReverse(&editor->panel55E8, 1);
  FillTilemapRange(gBgLayers, 0);
  FillTilemapRange(target_021a0b0c, 0);
}
