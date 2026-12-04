#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a0a6c[], target_021a0ad0[], target_021f10b0[],
    target_021f10c0[], target_021f10cc[], target_021f10dc[];
extern MemberCallbackRecord target_021eb480[];
void target_0203a7c8(), target_0200136c(u8 *),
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

extern "C" void ov004_021e8b80_usa_InitializeSceneNameEditor(u8 *s) {
  target_0200136c(target_021f10b0);
  target_02007f08(target_021a0a6c, 20, target_021f10c0, 0);
  target_020088e0(20, target_021f10cc, 0, 1);
  target_02009380(target_021a0ad0, target_021f10dc, 0, 0);
  target_020116a4(s + 0xfa40, 0);
  target_0200ea20(s + 87008, 1);
  target_0200ea20(s + 87376, 1);
  target_0200ea20(s + 87744, 1);
  target_02095568(0, s + 62964, 19);
  *(u8 **)(s + 16384) = (u8 *)static_cast<Secondary *>((Scene *)s);
  target_0203ac8c(s + 16296, 880, 9, 104, 52);
  s[62926] = 0;
  target_0203cd4c(s + 16296, 1);
  *(short *)(s + 62930) = 2;
  target_0200aa2c(s + 60944, 2);
  target_0200ea20(s + 16296, 0);
  target_0203b2b8(s + 16296, 0);
  target_0200ea20(s + 60744, 0);
  MemberCallbackRecord cb = target_021eb480[157];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 62936) = cb;
  target_0200ea20(s + 16296, 1);
  target_0203b330(s + 16296);
  target_0203b350(s + 16296, s + 62964);
  *(void (**)())(s + 62960) = target_0203a7c8;
  target_02012198(s + 145888, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 146068) = target_020bfc00;
}