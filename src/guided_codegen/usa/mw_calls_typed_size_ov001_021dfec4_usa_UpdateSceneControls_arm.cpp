/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021dfec4 ov001_021dfec4_usa_UpdateSceneControls
#define gSaveManager target_021a2d24
#define CommitSaveWithWorkerSync target_0202c25c
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gSaveManager[];
extern u8 target_021a5850[];
void CommitSaveWithWorkerSync(u8 *);
}
extern "C" void UpdateSceneControls_021dfec4(u8 *editor) {
  int result20 = GetMessageString(gMessageBank, 65542);
  SizePromptToText(editor, editor + 0x2618, result20, 512, 1, 11, 12, 20);
  ConfigurePromptWindow_02038514(editor, gNoCallback, gNoCallback);
  *(int *)(target_021a5850) = (*(int *)(target_021a5850) | 4096);
  CommitSaveWithWorkerSync(gSaveManager);
}
