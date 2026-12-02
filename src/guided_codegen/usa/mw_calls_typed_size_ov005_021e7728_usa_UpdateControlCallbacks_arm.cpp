#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_02205ed0;
extern MemberCallbackRecord target_02204fa0[];
void target_0200c084(u8 *, int);
void target_0200c250(u8 *, int, int);
void target_021e6ce8(u8 *);
void target_021fc26c(u8 *, Callback);
void target_021fc71c(u8 *, u8 *, int);
void target_021fcb2c(u8 *, int, u8 *, u8 *);
void target_021fcbf4(u8 *, int, int, int, int);
void target_021fce5c(u8 *);
void target_021fce78(u8 *, int, int, int);
void target_0220185c(u8 *, int, int, int);
u8 *target_02202524(u8 *, int);
void target_02202800(u8 *, int, int);
}
extern "C" void ov005_021e7728_usa_UpdateControlCallbacks(u8 *editor) {
  target_021e6ce8(editor);
  *(MemberCallbackRecord *)(editor + 0x2588) = target_020bfc00;
  target_02202800(editor, target_020bfc00.functionAddress,
                  target_020bfc00.encodedThisAdjustment);
  u8 *selectedResource = target_02202524(editor, *(int *)(editor + 0x25b8));
  target_0200c250(editor + 0x28cc8, 11, (int)selectedResource);
  int result96 = target_0200c3cc(target_021a2760, 458895);
  target_0200c084(editor + 0x28cc8, result96);
  target_021fcb2c(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_02204fa0[487];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_02204fa0[412];
  callback0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                  target_020bfc00, target_020bfc00);
  target_021fce5c(editor);
  target_021fcbf4(editor, 0, 1, *(int *)(editor + 0x25b8),
                  *(int *)(editor + 0x25c0));
  target_021fce78(editor, *(int *)(editor + 0x25b8), 0, 1);
  target_0220185c(editor, 1, 0, 1);
  target_0220185c(editor, 3, 0, 1);
  target_0220185c(editor, 4, 0, 1);
  *(u8 *)(editor + 0x25de) = 0;
  target_0200c250(editor + 0x28cc8, 0, *(int *)(editor + 0x39fb0));
  int result424 = target_0200c3cc(target_021a2760, 458752);
  target_0200c084(editor + 0x28cc8, result424);
  target_021fc71c(editor, (u8 *)(*(int *)(editor + 0x28ccc)), 1);
  target_021fc26c(editor, target_02205ed0);
}
