/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartGraphicsEditorExit ov017_021f4fec_usa_point_update
#define StopSoundHandle_02005be0 target_02005be0_a2
#define gGraphicsEditTarget target_021a2c94
#define ResetMenuSoundState target_02005f8c_a2
#define ShowControlWithParams target_02012198_a5
#define WriteCanvasToEditTarget target_021f51f4_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u8 target_020ca010[];
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern GraphicsCallback target_02202600[]; /* the callback table */
extern void StopSoundHandle_02005be0(GraphicsSound *, s32);
extern void ResetMenuSoundState(void *, s32);
extern void ShowControlWithParams(void *, s32, s32, s32, u8);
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
  StopSoundHandle_02005be0(&editor->toolSound, 0);
  StopSoundHandle_02005be0(&editor->strokeSound, 0);
  StopSoundHandle_02005be0(&editor->canvasScrollSound, 0);
  editor->controlFlags = editor->controlFlags | GRAPHICS_SCENE_BUSY;
  ShowControlWithParams(editor->gridControl, 2, 0x10, 1, 1);
  {
      GraphicsCallback callback = target_02202600[CALLBACK_EXIT_SCENE];
      callback.thisAdjust -= 0x70;
      editor->gridControlCallback = callback;
  }
  if (gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) {
    ResetMenuSoundState(target_020ca010, 0x10);
  }
  return;
}
