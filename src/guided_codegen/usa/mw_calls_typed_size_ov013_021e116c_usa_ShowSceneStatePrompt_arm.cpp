/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneStatePrompt_021e116c ov013_021e116c_usa_ShowSceneStatePrompt
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ResetPreviewPlayback target_021e06a0
#define CompareRecordDataSmall target_02032054
#define ShowSaveRestorePrompt target_021e13d8
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void ResetPreviewPlayback(u8 *, int);
extern u8 target_021c5d24[];
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
int CompareRecordDataSmall(u8 *, u8 *);
void ShowSaveRestorePrompt(u8 *);
}

extern "C" void ShowSceneStatePrompt_021e116c(u8 *editor) {
  ResetPreviewPlayback(editor, 0);
  if (target_021a2c24 == 1 || CompareRecordDataSmall(*(u8 **)(target_021cad24 + 0xb2c),
                                              *(u8 **)target_021c5d24)) {
    ShowSaveRestorePrompt(editor);
  } else {
    int resource = GetMessageString(target_021a2760, 786437);
    SizePromptToText(editor, editor + 0x2500, resource, 512, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = SceneThunk_CallMember38Virtual08_021e3440[10];
    callback1.encodedThisAdjustment -= 112;
    callback0 = SceneThunk_CallMember38Virtual08_021e3440[25];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
