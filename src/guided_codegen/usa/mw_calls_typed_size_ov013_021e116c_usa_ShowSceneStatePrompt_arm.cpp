/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneStatePrompt_021e116c ov013_021e116c_usa_ShowSceneStatePrompt
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define ResetPreviewPlayback target_021e06a0
#define AreRecordsEqual target_02032054
#define ShowSaveRestorePrompt target_021e13d8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern int gEditLock;
void ResetPreviewPlayback(u8 *, int);
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021e3440[];
int AreRecordsEqual(u8 *, u8 *);
void ShowSaveRestorePrompt(u8 *);
}

extern "C" void ShowSceneStatePrompt_021e116c(u8 *editor) {
  ResetPreviewPlayback(editor, 0);
  if (gEditLock == 1 || AreRecordsEqual(*(u8 **)(gSaveManagerHigh + 0xb2c),
                                              *(u8 **)target_021c5d24)) {
    ShowSaveRestorePrompt(editor);
  } else {
    int resource = GetMessageString(gMessageBank, 786437);
    SizePromptToText(editor, editor + 0x2500, resource, 512, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021e3440[10];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021e3440[25];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, 0, callback0, callback1, gNoCallback,
                    gNoCallback, gNoCallback);
  }
}
