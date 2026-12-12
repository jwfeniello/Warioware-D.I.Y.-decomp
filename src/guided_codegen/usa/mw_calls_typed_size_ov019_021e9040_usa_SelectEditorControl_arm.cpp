/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorControl ov019_021e9040_usa_SelectEditorControl
#define SetEditorControlByIndex target_02206510
#define MoveSpriteToObjectPos target_0200f144
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
int SetEditorControlByIndex(u8 *, int, int, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), PlaySoundEffect(u8 *, int),
    ResetEditorIdleTimer(u8 *);
}
extern "C" void SelectEditorControl(u8 *editor,
                                                       u8 *control) {
  if (SetEditorControlByIndex(editor, *(int *)(editor + 0x2b768),
                      *(int *)(editor + 0x2b76c), *(int *)(editor + 0x2b808)))
    return;
  *(int *)(editor + 0x2b81c) = control[0xbc];
  MoveSpriteToObjectPos(editor + 0x207d8, control, 8, 4);
  *(int *)(editor + 0xf37c) = 0;
  SetControlVisibility(editor + 0xf370, 0);
  MemberCallbackRecord p = {target_0220b5e0[96].functionAddress,
                            target_0220b5e0[96].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + 0xf3cc) = p;
  PlaySoundEffect(editor + 0x29d8, 14);
  ResetEditorIdleTimer(editor);
}
