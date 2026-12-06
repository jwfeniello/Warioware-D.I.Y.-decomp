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

struct L {
  u8 pad0[0x3fa8];
  u8 obj[0x58];
  u8* owner;
  u8 pad1[0xad44];
  u8 w1[1];
  u8 pad2[0xc7];
  u8 w2[1];
  u8 pad3[0x7bd];
  u8 flag[1];
  u8 pad4[0x3];
  short mode;
  u8 pad5[0x4];
  MemberCallbackRecord cb;
  u8 pad6[0x10];
  void (*fn)();
  u8 name[1];
  u8 pad7[0x44b];
  u8 list[1];
  u8 pad8[0x599f];
  u8 s0[1];
  u8 pad9[0x16f];
  u8 s1[1];
  u8 pad10[0x16f];
  u8 s2[1];
  u8 pad11[0xe31f];
  u8 btn[1];
  u8 pad12[0xb3];
  MemberCallbackRecord btncb;
};
extern "C" void ov004_021e8b80_usa_InitializeSceneNameEditor(L *s) {
  target_0200136c(target_021f10b0);
  target_02007f08(target_021a0a6c, 20, target_021f10c0, 0);
  target_020088e0(20, target_021f10cc, 0, 1);
  target_02009380(target_021a0ad0, target_021f10dc, 0, 0);
  target_020116a4(s->list, 0);
  target_0200ea20(s->s0, 1);
  target_0200ea20(s->s1, 1);
  target_0200ea20(s->s2, 1);
  target_02095568(0, s->name, 19);
  s->owner = (u8 *)static_cast<Secondary *>((Scene *)s);
  target_0203ac8c(s->obj, 880, 9, 104, 52);
  s->flag[0] = 0;
  target_0203cd4c(s->obj, 1);
  target_0200aa2c(s->w2, s->mode = 2);
  target_0200ea20(s->obj, 0);
  target_0203b2b8(s->obj, 0);
  target_0200ea20(s->w1, 0);
  MemberCallbackRecord cb = target_021eb480[157];
  cb.encodedThisAdjustment -= 112;
  s->cb = cb;
  target_0200ea20(s->obj, 1);
  target_0203b330(s->obj);
  target_0203b350(s->obj, s->name);
  s->fn = target_0203a7c8;
  target_02012198(s->btn, 1, 16, 1, 1);
  s->btncb = target_020bfc00;
}