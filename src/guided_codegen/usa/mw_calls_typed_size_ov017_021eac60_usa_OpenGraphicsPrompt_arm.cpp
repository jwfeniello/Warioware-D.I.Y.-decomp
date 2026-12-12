/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGraphicsPrompt_021eac60 ov017_021eac60_usa_OpenGraphicsPrompt
#define gMessageBank target_021a2760
#define GetObjectAnimationByte16 target_02031458
#define GetMessageString target_0200c3cc
#define SetWidgetTextFromTable target_02037c78
#define PlaySoundEffect target_02005ba4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptActions_02038290 target_02038290
#define ClosePromptAndRestoreState target_021eca38
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define AnimatePromptTextFromTable target_02037cf8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 gMessageBank[], target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int GetObjectAnimationByte16(u8 *, int, int), GetMessageString(u8 *, int);
void SetWidgetTextFromTable(u8 *, u8 *, int), PlaySoundEffect(u8 *, int),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    ClosePromptAndRestoreState(u8 *);
}
extern "C" void OpenGraphicsPrompt_021eac60(u8 *editor, u8 *control) {
  if (FinishGraphicsToolStep_021f4ea4(editor))
    return;
  if (GetObjectAnimationByte16(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                      target_021a2c8c) == 1) {
    AnimatePromptTextFromTable(editor, control, 1, 0);
    PlaySoundEffect(editor + 0x2b64, 3);
    return;
  }
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetWidgetTextFromTable(editor, control, 0);
  SetSelectionPromptLayout(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b14,
                  GetMessageString(gMessageBank, 0xe0003), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p49, p48, p47, p46;
  p46 = target_02202600[46];
  p46.encodedThisAdjustment -= 112;
  p47 = target_02202600[47];
  p47.encodedThisAdjustment -= 112;
  p48 = target_02202600[48];
  p48.encodedThisAdjustment -= 112;
  p49 = target_02202600[49];
  p49.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, p49, p48, p47, p46, target_020bfc00);
  ClosePromptAndRestoreState(editor);
}
