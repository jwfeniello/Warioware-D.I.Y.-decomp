#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_02206000;
extern MemberCallbackRecord target_02205fa0[];
void target_021fc26c(u8 *, Callback);
void target_021fff34(u8 *, int, int, MemberCallbackRecord);
void target_0220185c(u8 *, int, int, int);
}
extern "C" void ov005_021e6860_usa_ConfigureSceneCallbacks(u8 *editor) {
  target_021fff34(editor, 1, 1, target_02205fa0[13]);
  target_021fc26c(editor, target_02206000);
  *(u8 *)(editor + 0x264c) = (*(u8 *)(editor + 0x264c) & ~128);
  target_0220185c(editor, 2, 0, 0);
}
