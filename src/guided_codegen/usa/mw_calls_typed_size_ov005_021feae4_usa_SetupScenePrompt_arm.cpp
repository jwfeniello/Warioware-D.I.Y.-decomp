#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_022050d0;
extern MemberCallbackRecord target_02204fa0[];
void target_0200c084(u8 *, int);
void target_0200c250(u8 *, int, int);
void target_021fc26c(u8 *, Callback);
void target_021fcb2c(u8 *, int, u8 *, u8 *);
void target_021fff34(u8 *, int, int, MemberCallbackRecord);
}
extern "C" void ov005_021feae4_usa_SetupScenePrompt(u8 *editor) {
  target_021fc26c(editor, target_022050d0);
  target_021fff34(editor, 1, 0, target_02204fa0[10]);
  target_0200c250(editor + 0x28cc8, 0, *(int *)(editor + 0x39fb0));
  target_0200c084(editor + 0x28cc8,
                  target_0200c3cc(target_021a2760, *(int *)(editor + 0x28e54)));
  target_021fcb2c(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[36];
  pos0.encodedThisAdjustment -= 112;
  target_02038514(editor, pos0, target_020bfc00);
}
