/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFramePickerPrompt ov017_021ec4b4_usa_local_context
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditAnimation target_021a2c8c
#define gMessageBank target_021a2760
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define GetMessageString target_0200c3cc
#define GetObjectSize target_02030fec
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawEditorPromptBackground target_02038ca0
#define RefreshGraphicsFramePreviews target_021f489c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern s32 gMessageBank;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditFrame; /* frame being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */
extern s32 gSaveWriteRecord; /* the microgame being edited */
s32 GetObjectArtFrameCount(s32, s32, s32);
s8 *GetMessageString(M2C_UNK *, s32);
u8 GetObjectSize(s32, s32);
void SetControlVisibility(GraphicsWidget *, s32);
void SetAnimationActive(GraphicsWidget *, s32);
void MoveControlToControl(GraphicsWidget *, GraphicsWidgetList *);
void SetEntryAnimation(GraphicsWidget *, s32, s32);
void DrawEditorPromptBackground(GraphicsEditor *, GraphicsSurface *, s32);
void RefreshGraphicsFramePreviews(GraphicsEditor *, s32);

/* End callback of the slide to the frame stage of the frame picker (entry
 * 35): clears GRAPHICS_SCENE_BUSY, shows the cursor, activates the back
 * button, shows message 0xE001C and the frame previews, and picks frame 0.
 * When that is the frame being edited, button [33] gets animation 2 (it
 * cannot be pasted onto itself) and the cursor stays; otherwise the cursor
 * moves onto the list of frame 0 with the object size as its animation and
 * [33] is shown. */
void ShowFramePickerPrompt(GraphicsEditor *editor) {
  s32 animation;
  u32 pickedAnimation;
  u32 pickedFrame;
  u8 size;

  editor->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  SetControlVisibility(&editor->pickerWidgets[PICKER_CURSOR], 1);
  SetAnimationActive(&editor->pickerWidgets[PICKER_BACK_BUTTON], 1);
  SetEntryAnimation(&editor->pickerWidgets[PICKER_BACK_BUTTON], 1, 0);
  DrawEditorPromptBackground(editor, &editor->promptImages[0],
      (s32)GetMessageString(&gMessageBank, 0xE001C));
  RefreshGraphicsFramePreviews(editor, 1);
  s32 *context = &gSaveWriteRecord;
  GetObjectArtFrameCount((*context), gGraphicsEditObject, (s32)editor->pickerAnimation);
  editor->pickerFrame = 0;
  pickedAnimation = editor->pickerAnimation;
  if (gGraphicsEditAnimation == pickedAnimation) {
    pickedFrame = editor->pickerFrame;
    if (gGraphicsEditFrame == pickedFrame) {
      /* The test again: without it the code differs. */
      if ((gGraphicsEditAnimation == pickedAnimation) && (gGraphicsEditFrame == pickedFrame)) {
        animation = 2;
      } else {
        animation = 0;
      }
      SetEntryAnimation(&editor->pickerWidgets[PICKER_OK_BUTTON], 0, animation);
      return;
    }
  }
  size = GetObjectSize((*context), gGraphicsEditObject);
  MoveControlToControl(&editor->pickerWidgets[PICKER_CURSOR],
      &editor->pickerFrameSlots[editor->pickerFrame]);
  SetEntryAnimation(&editor->pickerWidgets[PICKER_CURSOR], 1, (s32)size);
  SetControlVisibility(&editor->pickerWidgets[PICKER_CURSOR], 1);
  SetControlVisibility(&editor->pickerWidgets[PICKER_OK_BUTTON], 1);
}
