#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_020c1dbc[];
extern MemberCallbackRecord target_020c1bf4[];
void target_0203dc58(u8 *), target_02008d08(u8 *, int),
    target_0200ef44(u8 *, int, int), target_020118bc(u8 *, int, int, int),
    target_0200aa2c(u8 *, int), target_0200ea20(u8 *, int),
    target_02010eb0(u8 *, u8 *),
    target_020114b0(u8 *, u8 *, u8 *, int, u8 *, int, int, int),
    target_0203fe00(u8 *), target_0203ff2c(u8 *, int);
}
struct Key {
  u8 body[0x174];
};

extern "C" void main_0203d8a4_usa_InitializeTextKeyboardControls(u8 *s) {
  target_0203dc58(s);
  *(int *)(target_020c94f4 + 0x34) = 1;
  target_02008d08(target_021a0af8, 3);
  target_0200ef44(s + 0x8804, 0, -2);
  *(u8 **)(s + 0x885c) = s;
  *(MemberCallbackRecord *)(s + 0x8860) = target_020c1bf4[0];
  target_020118bc(s + 38196, *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  target_0200aa2c(s + 38396, 147);
  target_0200ea20(s + 38196, 0);
  *(short *)(s + 0x954e) = 16;
  *(short *)(s + 0x9550) = 16;
  s[0x954c] = 255;
  target_02010eb0(s + 0x8804, s + 38196);
  *(int *)(s + 0x953c) = 0;
  *(u8 **)(s + 0x958c) = s;
  target_020118bc(s + 34452, *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  target_0200aa2c(s + 34652, 142);
  target_0200ea20(s + 34452, 0);
  s[0x86ac] = 1;
  target_02010eb0(s + 0x8804, s + 34452);
  target_020118bc(s + 34084, *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  target_0200aa2c(s + 34284, 141);
  target_02010eb0(s + 0x8804, s + 34084);
  target_020118bc(s + 38564, *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  target_0200aa2c(s + 38764, 148);
  target_0200ea20(s + 38564, 0);
  *(short *)(s + 0x96b8) = 32;
  *(short *)(s + 0x96ba) = 34;
  *(short *)(s + 0x96be) = 16;
  *(short *)(s + 0x96c0) = 16;
  target_02010eb0(s + 0x8804, s + 38564);
  *(int *)(s + 0x96ac) = 0;
  target_020118bc(s + 38932, *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  target_0200aa2c(s + 39132, 0);
  target_0200ea20(s + 38932, s[0x99b4]);
  target_02010eb0(s + 0x8804, s + 38932);
  int i;
  Key *keys = (Key *)(s + 0xe8);
  int stride = 0x174;
  for (i = 0; i < 91; ++i) {
    u8 *key = s + 0xe8 + i * stride;
    target_020118bc(key, *(int *)(s + 0xd8), 0, *(unsigned short *)(s + 0xe0));
    *((s + i * stride) + 420) = i;
    *(short *)((s + i * stride) + 258) = 16;
    *(short *)((s + i * stride) + 260) = 16;
    *((s + i * stride) + 256) = i + 3;
    target_0200ea20(key, 0);
    *(u8 **)((s + i * stride) + 320) = s;
    *(MemberCallbackRecord *)((s + i * stride) + 340) = target_020c1bf4[26];
    *(MemberCallbackRecord *)((s + i * stride) + 348) = target_020c1bf4[30];
    *(MemberCallbackRecord *)((s + i * stride) + 372) = target_020c1bf4[29];
    *(MemberCallbackRecord *)((s + i * stride) + 380) = target_020c1bf4[28];
    target_02010eb0(s + 0x8804, key);
  }
  s[0x88d8] = 1;
  target_020114b0(s + 0x88dc, s + 0x89b4, target_020c1dbc, 8, s,
                  *(int *)(s + 0xd8), *(int *)(s + 0xdc),
                  *(unsigned short *)(s + 0xe0));
  *(u8 **)(s + 0x8934) = s;
  *(MemberCallbackRecord *)(s + 35128) = target_020c1bf4[27];
  *(MemberCallbackRecord *)(s + 37616) = target_020c1bf4[10];
  *(MemberCallbackRecord *)(s + 37984) = target_020c1bf4[25];
  target_02010eb0(s, s + 0x8804);
  target_02010eb0(s, s + 0x88dc);
  target_0203fe00(s);
  target_0203ff2c(s, *(int *)(s + 0x9990));
}
