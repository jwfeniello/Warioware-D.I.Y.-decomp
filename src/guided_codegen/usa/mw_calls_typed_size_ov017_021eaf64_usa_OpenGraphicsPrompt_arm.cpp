/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsPrompt_021eaf64 ov017_021eaf64_usa_OpenGraphicsPrompt
#define gMessageBank target_021a2760
#define GetObjectAnimationByte15 target_020310a4
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define PlaySoundEffect target_02005ba4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetControlPositionAndRefresh target_0200ef44
#define SetAnimationSpeedIcon target_021f4334
#define StopSoundHandle_02005be0 target_02005be0
#define ApplySpriteOnce target_02005bbc
#define ClosePromptAndRestoreState target_021eca38
#define CheckGraphicsToolRestriction target_021f5f7c
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[], target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int GetObjectAnimationByte15(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(u8 *, u8 *, int), PlaySoundEffect(u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    SetControlPositionAndRefresh(u8 *, short, short), SetAnimationSpeedIcon(u8 *),
    StopSoundHandle_02005be0(u8 *, int), ApplySpriteOnce(u8 *, short),
    ClosePromptAndRestoreState(u8 *);
}
extern "C" void OpenGraphicsPrompt_021eaf64(u8 *editor, u8 *control) {
  if (CheckGraphicsToolRestriction(editor))
    return;
  if (!editor[0x1cda8]) {
    AnimatePromptTextFromTable(editor, control, 0, 0);
    PlaySoundEffect(editor + 0x2b64, 3);
    return;
  }
  int selection = GetObjectAnimationByte15(*(u8 **)(target_021cad24 + 0xb2c),
                                  target_021a2bcc, target_021a2c8c);
  ActivateButtonAndPlaySound(editor, control, 0, selection * 3 + 1, 0);
  SetWidgetTextFromTable(editor, editor + 0x14008 + selection * 0x170, 0);
  *(int *)(editor + 0x1cdb4) = selection;
  SetSelectionPromptLayout(editor, 6, 4, 20, 16, 7, 6, 18, 2, editor + 0x2b00,
                  GetMessageString(gMessageBank, 0xe0013), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p43, p42, p41;
  p41 = target_02202600[41];
  p41.encodedThisAdjustment -= 112;
  p42 = target_02202600[42];
  p42.encodedThisAdjustment -= 112;
  p43 = target_02202600[43];
  p43.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(editor, editor + 0x13f30, p43, p42, target_020bfc00, p41);
  ClosePromptAndRestoreState(editor);
  SetControlPositionAndRefresh(editor + 0x14738,
                  *(short *)(editor + selection * 0x170 + 0x1401c),
                  *(short *)(editor + selection * 0x170 + 0x1401e));
  SetAnimationSpeedIcon(editor);
  u8 *item = *(u8 **)(editor + 0x1400c + selection * 0x170);
  StopSoundHandle_02005be0(editor + 0x2b6c, 0);
  ApplySpriteOnce(editor + 0x2b6c, *(short *)(item + 20));
}
