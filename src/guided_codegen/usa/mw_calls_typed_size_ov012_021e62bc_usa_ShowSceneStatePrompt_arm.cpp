/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneStatePrompt_021e62bc ov012_021e62bc_usa_ShowSceneStatePrompt
#define ResetCreationPreviewControls target_021e2acc
#define CompareGameRecordData target_020308d8
#define ResetCursorAndCheckStack target_021e662c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void ResetCreationPreviewControls(u8 *, int);
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021ecd00[];
int CompareGameRecordData(u8 *, u8 *);
void ResetCursorAndCheckStack(u8 *);
}

extern "C" void ShowSceneStatePrompt_021e62bc(u8 *editor) {
  ResetCreationPreviewControls(editor, 0);
  if (target_021a2c24 == 1 || CompareGameRecordData(*(u8 **)(target_021cad24 + 0xb2c),
                                              *(u8 **)target_021c5d24)) {
    ResetCursorAndCheckStack(editor);
  } else {
    int resource = GetMessageString(gMessageBank, 655381);
    SizePromptToText(editor, editor + 0x27e4, resource, 608, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021ecd00[28];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021ecd00[8];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
