#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a0a6c[], target_021a0ad0[], target_021f268c[],
    target_021f269c[], target_021f26a8[], target_021f26b8[];
extern MemberCallbackRecord target_021ef7c0[];
void target_0203a708(), target_0200136c(u8 *),
    target_02007f08(u8 *, int, u8 *, int), target_020088e0(int, u8 *, int, int),
    target_02009380(u8 *, u8 *, int, int), target_021e751c(u8 *),
    target_020116a4(u8 *, int), target_02095568(int, u8 *, int),
    target_0203ac8c(u8 *, int, int, int, int), target_0203cd4c(u8 *, int),
    target_0200aa2c(u8 *, int), target_0200ea20(u8 *, int),
    target_0203b2b8(u8 *, int), target_0203b330(u8 *),
    target_0203b350(u8 *, u8 *), target_02012198(u8 *, int, int, int, int);
}

struct Primary {
  char bytes[56];
};
struct Secondary {
  int tag;
};
struct Scene : Primary, Secondary {};
typedef void (Scene::*SceneCallback)();
typedef void (Secondary::*BaseCallback)();

extern "C" void ov002_021ecce8_usa_InitializeSceneNameEditor(u8 *s) {
  target_0200136c(target_021f268c);
  target_02007f08(target_021a0a6c, 20, target_021f269c, 0);
  target_020088e0(20, target_021f26a8, 0, 1);
  target_02009380(target_021a0ad0, target_021f26b8, 0, 0);
  target_021e751c(s);
  target_02095568(0, s + 187440, 19);
  *(u8 **)(s + 140860) = (u8 *)static_cast<Secondary *>((Scene *)s);
  target_0203ac8c(s + 140772, 880, 9, 104, 52);
  s[187402] = 0;
  target_0203cd4c(s + 140772, 1);
  *(short *)(s + 187406) = 2;
  target_0200aa2c(s + 185420, 2);
  target_0200ea20(s + 140772, 0);
  target_0203b2b8(s + 140772, 0);
  target_0200ea20(s + 185220, 0);
  MemberCallbackRecord cb = target_021ef7c0[147];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 187412) = cb;
  target_0200ea20(s + 140772, 1);
  target_0203b330(s + 140772);
  target_0203b350(s + 140772, s + 187440);
  *(void (**)())(s + 187436) = target_0203a708;
  target_02012198(s + 139404, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 139584) = target_020bfc00;
}