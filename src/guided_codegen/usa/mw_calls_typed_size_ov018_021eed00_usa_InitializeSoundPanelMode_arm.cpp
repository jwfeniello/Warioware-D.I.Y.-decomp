/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSoundPanelMode ov018_021eed00_usa_InitializeSoundPanelMode
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptTextImmediate target_02039814
#define SetEntryAnimation target_02011960
#define InitScorePlaybackView target_021f5fec
#define SelectArrangementSlot target_021f6df4
#define SetSoundEditorMode target_021f66a4
#define HideBgLayers_021f43fc target_021f43fc
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetPromptTextImmediate(u8 *, int),
    SetEntryAnimation(u8 *, int, int), InitScorePlaybackView(u8 *),
    SelectArrangementSlot(u8 *, int, int), SetSoundEditorMode(u8 *, int),
    SetSpriteAnimationIndex(u8 *, int), HideBgLayers_021f43fc(u8 *);
}
extern "C" void InitializeSoundPanelMode(u8 *editor,
                                                            u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x170009));
  SetEntryAnimation(editor + 0xaa7c, 2, 0);
  {
    MemberCallbackRecord p = {target_0220a244[36].functionAddress,
                              target_0220a244[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xaae8) = p;
  }
  InitScorePlaybackView(editor);
  SelectArrangementSlot(editor, 0, 0);
  SetSoundEditorMode(editor, 0);
  SetSpriteAnimationIndex(editor + 0xdadc, 142);
  SetSpriteAnimationIndex(editor + 0xdc4c, 145);
  editor[0xda40] |= 4;
  editor[0xdbb0] |= 4;
  HideBgLayers_021f43fc(editor);
  editor[0xa81e] = 1;
}
