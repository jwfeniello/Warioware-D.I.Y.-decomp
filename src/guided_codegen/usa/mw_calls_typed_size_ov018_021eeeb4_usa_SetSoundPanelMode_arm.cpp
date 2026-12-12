/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelMode_021eeeb4 ov018_021eeeb4_usa_SetSoundPanelMode
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorMode target_021f66a4
#define HideBgLayers_021f43fc target_021f43fc
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorMode(u8 *, int);
void HideBgLayers_021f43fc(u8 *);
}
extern "C" void SetSoundPanelMode_021eeeb4(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 1, 1, 0);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 1507332));
  MemberCallbackRecord p = {target_0220a244[75].functionAddress,
                            target_0220a244[75].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(control + 0x6c) = p;
  SetSoundEditorMode(editor, 0);
  editor[0xda40] |= 4;
  *(int *)(editor + 0xdb08) = 0;
  editor[0xdbb0] |= 4;
  *(int *)(editor + 0xdc78) = 0;
  HideBgLayers_021f43fc(editor);
  editor[0xa81e] = 1;
}
