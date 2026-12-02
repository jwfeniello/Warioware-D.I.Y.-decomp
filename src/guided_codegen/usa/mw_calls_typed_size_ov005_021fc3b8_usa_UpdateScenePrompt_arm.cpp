#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
int target_021fc1d8(u8 *), target_02203548(u8 *), target_0202644c(u8 *),
    target_02201358(u8 *), target_02202b54(u8 *);
u8 *target_020263b8();
void target_021fc198(u8 *), target_020387d4(u8 *),
    target_021fc004(u8 *, int, MemberCallbackRecord),
    target_02005bb0(u8 *, int);
}
extern "C" void ov005_021fc3b8_usa_UpdateScenePrompt(u8 *scene) {
  if (!target_021fc1d8(scene))
    return;
  if (*(int *)(scene + 0x2588)) {
    if (!scene[0x2551])
      return;
    if (target_02203548(scene))
      return;
    if (target_0202644c(target_020263b8()))
      return;
    if (target_02201358(scene))
      return;
    target_021fc198(scene);
  }
  if (*(int *)(scene + 0x2588))
    return;
  if (*(int *)(scene + 0x2534) < 60)
    return;
  if (!target_02202b54(scene))
    return;
  target_020387d4(scene);
  target_021fc004(scene, 0, target_020bfc00);
  target_02005bb0(scene + 0x4bb80, 15);
}
