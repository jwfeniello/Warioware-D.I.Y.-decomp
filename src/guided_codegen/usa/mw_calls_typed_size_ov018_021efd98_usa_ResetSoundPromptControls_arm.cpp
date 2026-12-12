/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSoundPromptControls ov018_021efd98_usa_ResetSoundPromptControls
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define SetAnimationActive target_0200ee2c
#define ConfigurePromptActions_02038290 target_02038290
#define SetControlOffsetYAndRefresh target_0200f67c
#define EnableButtonAndRefresh target_0200e47c
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[], target_021a2b75, target_020c94f4[];
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    SetControlVisibility(u8 *, int), SetAnimationActive(u8 *, int),
    SetControlOffsetYAndRefresh(u8 *, int), EnableButtonAndRefresh(u8 *);
}
extern "C" void ResetSoundPromptControls(u8 *editor) {
  editor[0x58] &= ~128;
  if (target_021a2b75) {
    SizePromptToText(editor, editor + 0x2500,
                    GetMessageString(gMessageBank, 1441793), 544, 1, 11, 12,
                    20);
  } else {
    SizePromptToText(editor, editor + 0x2500,
                    GetMessageString(gMessageBank, 1441792), 544, 1, 11, 12,
                    20);
  }
  MemberCallbackRecord p61, p60;
  p60 = target_0220a244[60];
  p60.encodedThisAdjustment -= 112;
  p61 = target_0220a244[61];
  p61.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, p61, p60, target_020bfc00, target_020bfc00,
                  target_020bfc00);
  SetControlVisibility(editor + 0xe594, 0);
  *(int *)(target_020c94f4 + 16) = 22;
  SetAnimationActive(editor + 0xc84, 0);
  SetControlVisibility(editor + 0xc724, 0);
  SetControlOffsetYAndRefresh(editor + 0xc894, 64);
  EnableButtonAndRefresh(editor + 0xc894);
  SetAnimationActive(editor + 0xc894, 0);
  SetControlVisibility(editor + 0xc124, 0);
}
