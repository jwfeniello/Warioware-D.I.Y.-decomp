/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSelectionPrompt_021e5e10 ov018_021e5e10_usa_ShowSoundSelectionPrompt
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
#define IsSoundSlotEnabled target_021ec084
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetWidgetTextFromTable target_02037c78
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define DrawPromptWindowFrame target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlPositionAndRefresh target_0200ef44
#define InvokeWidgetCallback target_0200e814
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_02207820[];
extern u8 gMessageBank[], *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern short target_0220859a[], target_0220859c[];
int IsSoundSlotEnabled(u8 *), GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetMusicSettingSpriteFrame10C(u8 *, int),
    SetWidgetTextFromTable(u8 *, u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    DrawPromptWindowFrame(u8 *), SetSoundEditorPanelFlags_021e6f48(u8 *, int),
    SetControlPositionAndRefresh(u8 *, short, short);
void InvokeWidgetCallback(u8 *);
}
extern "C" void ShowSoundSelectionPrompt_021e5e10(u8 *editor,
                                                            u8 *control) {
  if (IsSoundSlotEnabled(editor))
    return;
  *(MemberCallbackRecord *)(editor + 0x94) = target_020bfc00;
  ActivateButtonAndPlaySound(editor, control, 0, 0, 0);
  SetMusicSettingSpriteFrame10C(editor, 1);
  int selection =
      (gMusicEditSong + gMusicEditPatternIndex * 0x114 + gMusicEditTrack)[268] + 2;
  SetWidgetTextFromTable(editor, editor + 135308 + selection * 0x170, 0);
  *(int *)(editor + 0x2b76c) =
      (gMusicEditSong + gMusicEditPatternIndex * 0x114 + gMusicEditTrack)[268];
  SetSelectionPromptLayout(editor, 6, 4, 20, 16, 8, 6, 16, 2, editor + 0x24fc,
                  GetMessageString(gMessageBank, 1179655), 768, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p1, p0;
  p0 = target_02207820[87];
  p0.encodedThisAdjustment -= 112;
  p1 = target_02207820[89];
  p1.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, editor + 135092, p1, p0, target_020bfc00,
                  target_020bfc00);
  DrawPromptWindowFrame(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  editor[0x441c] &= ~128;
  SetControlPositionAndRefresh(editor + 137884, target_0220859a[selection * 32],
                  target_0220859c[selection * 32]);
  *(short *)(editor + 0x21210) =
      *(short *)(editor + 0x210a0 + selection * 0x170);
  InvokeWidgetCallback(editor + 0x211fc);
}
