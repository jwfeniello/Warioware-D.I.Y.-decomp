/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelMode_021eedf4 ov018_021eedf4_usa_SetSoundPanelMode
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorMode target_021f66a4
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorMode(u8 *, int);
void SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void SetSoundPanelMode_021eedf4(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 1507333));
  MemberCallbackRecord p = {target_0220a244[20].functionAddress,
                            target_0220a244[20].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(control + 0x6c) = p;
  SetSoundEditorMode(editor, 1);
  editor[0xda40] &= ~4;
  editor[0xdbb0] &= ~4;
  SetSpriteAnimationIndex(editor + 0xdadc, 143);
  SetSpriteAnimationIndex(editor + 0xdc4c, 146);
  editor[0xa81e] = 0;
}
