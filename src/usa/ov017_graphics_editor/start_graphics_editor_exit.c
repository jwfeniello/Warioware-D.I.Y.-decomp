typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u8 gSound[];
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern GraphicsCallback gPaintScreenCallbacks[]; /* the callback table */
extern void StopSoundPlayer(GraphicsSound *, s32);
extern void StopMusic(void *, s32);
extern void StartDisplayFade(void *, s32, s32, s32, u8);
extern void WriteCanvasToEditTarget(GraphicsEditor *);

/* Entry 20 of the callback table: SaveSelectionAndExitScene. */
#define CALLBACK_EXIT_SCENE 20

/* Starts leaving the paint screen: writes the canvas back into the edited
 * data, stops the tool, stroke and scroll sounds, marks the scene busy and
 * starts the grid control animation with SaveSelectionAndExitScene as its
 * end callback. Resets the menu sounds unless an object is edited. */
void StartGraphicsEditorExit(GraphicsEditor *editor)
{
  WriteCanvasToEditTarget(editor);
  StopSoundPlayer(&editor->toolSound, 0);
  StopSoundPlayer(&editor->strokeSound, 0);
  StopSoundPlayer(&editor->canvasScrollSound, 0);
  editor->controlFlags = editor->controlFlags | GRAPHICS_SCENE_BUSY;
  StartDisplayFade(editor->gridControl, 2, 0x10, 1, 1);
  {
      GraphicsCallback callback = gPaintScreenCallbacks[CALLBACK_EXIT_SCENE];
      callback.thisAdjust -= 0x70;
      editor->gridControlCallback = callback;
  }
  if (gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) {
    StopMusic(gSound, 0x10);
  }
  return;
}
