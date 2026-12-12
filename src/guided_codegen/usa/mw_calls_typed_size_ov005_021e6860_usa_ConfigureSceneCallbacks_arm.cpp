/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneCallbacks_021e6860 ov005_021e6860_usa_ConfigureSceneCallbacks
#define StartTransferPromptAction target_021fc26c
#define ConfigureTransferPrompt target_021fff34
#define SetTransferSlotEnabled target_0220185c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_02206000;
extern MemberCallbackRecord target_02205fa0[];
void StartTransferPromptAction(u8 *, Callback);
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord);
void SetTransferSlotEnabled(u8 *, int, int, int);
}
extern "C" void ConfigureSceneCallbacks_021e6860(u8 *editor) {
  ConfigureTransferPrompt(editor, 1, 1, target_02205fa0[13]);
  StartTransferPromptAction(editor, target_02206000);
  *(u8 *)(editor + 0x264c) = (*(u8 *)(editor + 0x264c) & ~128);
  SetTransferSlotEnabled(editor, 2, 0, 0);
}
