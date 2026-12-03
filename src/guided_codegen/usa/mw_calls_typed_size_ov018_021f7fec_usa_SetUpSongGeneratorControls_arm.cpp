#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 raw[368];
};
extern "C" {
extern MemberCallbackRecord target_0220c3dc[];
extern u8 target_0220cb34[], target_0220cb40[], target_0220c634[],
    target_0220c774[], target_0220c8f4[], target_022007c4[], target_0220c574[],
    target_02200d18[];
void target_0200136c(void *), target_02009380(void *, void *, int, int),
    target_020114b0(void *, void *, void *, int, void *, int, int, int),
    target_02011960(void *, int, int), target_0200ea20(void *, int),
    target_0200d814(void *),
    target_0200d78c(void *, unsigned short, int, int, int, int, int),
    target_0200e47c(void *), target_02010eb0(void *, void *);
u8 *target_02088374(int, int);
}
#define I(o) (*(int *)(s + (o)))
#define U(o) (*(unsigned short *)(s + (o)))

extern "C" void ov018_021f7fec_usa_SetUpSongGeneratorControls(u8 *s) {
  target_0200136c(target_0220cb34);
  target_02009380(s + 0xec, target_0220cb40, 0, 0);
  *(u8 **)(s + 0x15c) = s;
  target_0200ea20(s + 0x104, 0);
  target_020114b0(s + 476, s + 692, target_0220c634, 5, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 564) = s;
  target_0200ea20(s + 476, 0);
  s[1616] = 0;
  for (int i = 0; i < 5; ++i)
    target_02011960(&((W *)(s + 692))[i], 0, U(0xe4));
  target_02011960(s + 692, 0, U(0xe4) + 1);
  target_020114b0(s + 2532, s + 2748, target_0220c774, 6, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 2620) = s;
  target_0200ea20(s + 2532, 0);
  s[4040] = 0;
  for (int i = 0; i < 6; ++i)
    target_02011960(&((W *)(s + 2748))[i], 0, U(0xe4));
  target_02011960(s + 2748, 0, U(0xe4) + 1);
  target_020114b0(s + 4956, s + 5172, target_0220c8f4, 9, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 5044) = s;
  target_0200ea20(s + 4956, 0);
  s[7568] = 0;
  for (int i = 0; i < 9; ++i)
    target_02011960(&((W *)(s + 5172))[i], 0, U(0xe4));
  target_02011960(s + 5172, 0, U(0xe4) + 1);
  target_020114b0(s + 8484, s + 8700, target_022007c4, 3, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 8572) = s;
  target_0200ea20(s + 8484, 0);
  for (int i = 0; i < 3; ++i)
    target_02011960(&((W *)(s + 8700))[i], 0, U(0xe4));
  u8 *res = *(u8 **)(s + 0x2370);
  unsigned short duration = 30;
  if (res) {
    u8 *obj = target_02088374(I(0xdc), *(unsigned short *)(res + 8));
    int total = 0;
    unsigned short len = *(unsigned short *)obj;
    for (unsigned i = 0; i < len; ++i)
      total += *(unsigned short *)(*(u8 **)(obj + 12) + i * 8 + 4);
    duration = total;
  }
  u8 *track = s + 0x2500;
  if (track) {
    target_0200d814(track);
    target_0200d78c(track, 0, -1, 256, 0, 0, 0);
    target_0200d78c(track, duration, -1, 0, 0, 0, 1);
    target_0200d78c(track, duration + 30, -1, 0, 0, 0, 1);
    track[8] &= ~2;
  }
  target_0200e47c(s + 0x24dc);
  target_020114b0(s + 9804, s + 10020, target_0220c574, 3, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 9892) = s;
  target_0200ea20(s + 9804, 0);
  for (int i = 0; i < 3; ++i)
    target_02011960(&((W *)(s + 10020))[i], 0, U(0xe4));
  *(MemberCallbackRecord *)(s + 10128) = target_0220c3dc[25];
  *(MemberCallbackRecord *)(s + 10144) = target_0220c3dc[31];
  *(MemberCallbackRecord *)(s + 10152) = target_0220c3dc[15];
  *(MemberCallbackRecord *)(s + 10120) = target_0220c3dc[28];
  target_020114b0(s + 11124, s + 11340, target_02200d18, 6, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 11212) = s;
  target_0200ea20(s + 11124, 0);
  for (int i = 0; i < 6; ++i)
    target_02011960(&((W *)(s + 11340))[i], 0, U(0xe4));
  target_02010eb0(s + 0x104, s + 476);
  target_02010eb0(s + 0x104, s + 2532);
  target_02010eb0(s + 0x104, s + 4956);
  target_02010eb0(s + 0x104, s + 8484);
  target_02010eb0(s + 0x104, s + 9804);
  target_02010eb0(s + 0x104, s + 11124);
  target_02010eb0(s, s + 0x104);
}
