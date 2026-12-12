/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundControlGrid ov018_021f1d08_usa_RestoreSoundControlGrid
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
struct Flags {
  unsigned char padding : 3, active : 1, rest : 4;
};
extern "C" {
extern u8 gMessageBank[];
extern short target_0220ad1c[];
int GetMessageString(u8 *, int);
void SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}
extern "C" void RestoreSoundControlGrid(u8 *editor) {
  SetSelectionPromptLayout(editor, 1, 0, 30, 21, 9, 2, 12, 2, editor + 0x2500,
                  GetMessageString(gMessageBank, 0x160009), 544, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p97, p45, p44, p43;
  p43 = target_0220a244[43];
  p43.encodedThisAdjustment -= 112;
  p44 = target_0220a244[44];
  p44.encodedThisAdjustment -= 112;
  p45 = target_0220a244[45];
  p45.encodedThisAdjustment -= 112;
  p97 = target_0220a244[97];
  p97.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, editor + 0x1904c, p97, p45, p44, p43);
  editor[0x1c5d0] = 1;
  editor[0x1c5d1] = 1;
  for (int i = 0; i < 5; ++i) {
    if (((Flags *)(editor + (i + 11) * 0x170 + 0xceb4))->active)
      editor[0x1c5d3] = 1;
  }
  if (editor[0x1c5d2]) {
    SetSpriteAnimationIndex(editor + 0xddbc, 176);
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  } else {
    SetSpriteAnimationIndex(editor + 0xddbc, 174);
    *(short *)(editor + 0xdd0a) = 110;
  }
  if (editor[0x22458])
    SetControlVisibility(editor + 0xad5c, 1);
  short y = target_0220ad1c[34], x = target_0220ad1c[33];
  MoveWidgetToAbsolutePositionAlt(editor + 0xabec, x, y, 8, 4);
  MoveWidgetToAbsolutePositionAlt(editor + 0xb114, x, y + 32, 8, 4);
}
