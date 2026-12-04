#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020c1bc8[], target_020c1bd4[], target_020c1be0[],
    target_020c1be8[], target_020c88a4[];
extern MemberCallbackRecord target_020c1b1c[];
int target_0200b288(u8 *, u8 *, int), target_0200b360(u8 *, u8 *, int),
    target_0200aa84(u8 *);
u8 *target_02008ac0(int);
void target_0203b2e8(u8 *), target_0200136c(u8 *),
    target_0200aff0(int, u8 *, int, int), target_020118bc(u8 *, int, int, int),
    target_0200aa2c(u8 *, short), target_02010eb0(u8 *, u8 *),
    target_0200f790(u8 *, int), target_0200f7c8(u8 *, int),
    target_0200f7ac(u8 *, int), target_0200ea20(u8 *, int),
    target_01ff82f0(u8 *, int, int),
    target_02002b00(u8 *, u8 *, u8 *, int, int), target_0203c1b8(u8 *),
    target_0203b250(u8 *, int, int, int, int);
}
struct Key {
  u8 body[0x170];
};

extern "C" void main_0203ac8c_usa_InitializeNameKeyboardLayout(u8 *s, int bank,
                                                               int length,
                                                               int x, int y) {
  target_0203b2e8(s);
  *(int *)(s + 0xb4d4) = 0;
  s[0xb624] = 0;
  s[0xb625] = 0;
  target_0200136c(target_020c1bc8);
  target_0200aff0(16, target_020c1bd4, bank * 128, 0);
  *(int *)(s + 0xd8) = target_0200b288(s + 0xe0, target_020c1be0, 0);
  *(int *)(s + 0xdc) = target_0200b360(s + 0xe4, target_020c1be8, 0);
  for (int i = 0; i < 65; i++) {
    u8 *row = s + 0x170 * i;
    target_020118bc(((u8 *)((Key *)(s + 1760) + i)), *(int *)(s + 0xe0),
                    *(int *)(s + 0xe4), bank);
    target_0200aa2c(((u8 *)((Key *)(s + 1760) + i)) + 0xc8, (short)(i + 22));
    *(short *)(row + 1780) = 44 + (i % 13) * 16;
    *(short *)(row + 1782) = 84 + (i / 13) * 16;
    *(short *)(row + 1786) = 8;
    *(short *)(row + 1788) = 8;
    row[0x79c] = i;
    *(u8 **)(row + 1848) = s;
    *(MemberCallbackRecord *)(row + 1868) = target_020c1b1c[6];
    target_02010eb0(s, ((u8 *)((Key *)(s + 1760) + i)));
  }
  for (int i = 0; i < 3; i++) {
    u8 *key = (u8 *)((Key *)(s + 25680) + i);
    u8 *row = s + 0x170 * i;
    target_020118bc(key, *(int *)(s + 0xe0), *(int *)(s + 0xe4), bank);
    *(short *)(row + 25700) = 21;
    *(short *)(row + 25702) = 91 + i * 16;
    *(short *)(row + 25706) = 12;
    *(short *)(((u8 *)s + 0x170 * i) + 25708) = 8;
    row[0x650c] = i;
    *(u8 **)(row + 25768) = s;
    *(MemberCallbackRecord *)(row + 25788) = target_020c1b1c[3];
    target_02010eb0(s, key);
  }
  u8 *fieldBase = s + 0xe0;
  target_020118bc(s + 30464, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 30664, 18);
  *(short *)(s + 30490) = 12;
  *(short *)(s + 30492) = 8;
  *(u8 **)(s + 30552) = s;
  *(MemberCallbackRecord *)(s + 30572) = target_020c1b1c[2];
  target_02010eb0(s, s + 30464);
  target_020118bc(s + 44080, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 44280, *(short *)(s + 0xb628));
  *(short *)(s + 44100) = 234;
  *(short *)(s + 44102) = 181;
  target_0200f790(s + 44080, 48);
  *(short *)(s + 44106) = 18;
  *(short *)(s + 44108) = 8;
  *(u8 **)(s + 44168) = s;
  *(MemberCallbackRecord *)(s + 44188) = target_020c1b1c[5];
  target_02010eb0(s, s + 44080);
  target_020118bc(s + 44448, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 44648, *(short *)(s + 0xb62a));
  *(short *)(s + 44468) = 22;
  *(short *)(s + 44470) = 181;
  target_0200f7c8(s + 44448, 48);
  *(short *)(s + 44474) = 18;
  *(short *)(s + 44476) = 8;
  *(u8 **)(s + 44536) = s;
  *(MemberCallbackRecord *)(s + 44556) = target_020c1b1c[4];
  target_02010eb0(s, s + 44448);
  target_020118bc(s + 44816, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 45016, 20);
  *(short *)(s + 44836) = 128;
  *(short *)(s + 44838) = 181;
  target_0200f7ac(s + 44816, 48);
  *(short *)(s + 44842) = 24;
  *(short *)(s + 44844) = 8;
  *(u8 **)(s + 44904) = s;
  *(MemberCallbackRecord *)(s + 44924) = target_020c1b1c[0];
  target_0200ea20(s + 44816, 0);
  target_02010eb0(s, s + 44816);
  for (int i = 0; i < 36; i++) {
    u8 *key = (u8 *)((Key *)(s + 30832) + i);
    target_020118bc(key, *(int *)(s + 0xe0), *(int *)(s + 0xe4), bank);
    target_0200aa2c(key + 0xc8, (short)(87 + i));
    u8 *row = s + 0x170 * i;
    *(short *)(row + 30858) = 8;
    *(short *)(row + 30860) = 8;
    *(u8 **)(row + 30920) = s;
    *(MemberCallbackRecord *)(row + 30940) = target_020c1b1c[1];
    row[0x792c] = i;
    target_02010eb0(s, key);
  }
  target_020118bc(s + 45184, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 45384, 9);
  *(short *)(s + 45204) = x + (*(int *)(s + 0xb4dc)) * 16;
  *(short *)(s + 45206) = y;
  target_02010eb0(s, s + 45184);
  target_020118bc(s + 45552, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 45752, 6);
  target_020118bc(s + 45920, *(int *)(fieldBase), *(int *)(s + 0xe4), bank);
  target_0200aa2c(s + 46120, 7);
  {
    int tile = target_0200aa84(s + 45752);
    target_01ff82f0(s + 232, 2, 2);
    target_02002b00(target_020c88a4, target_02008ac0(24) + tile * 128,
                    *(u8 **)(s + 236), 128, 1);
  }
  {
    int tile = target_0200aa84(s + 46120);
    target_01ff82f0(s + 272, 2, 2);
    target_02002b00(target_020c88a4, target_02008ac0(24) + tile * 128,
                    *(u8 **)(s + 276), 128, 1);
  }
  target_0203c1b8(s);
  target_0203b250(s, *(int *)(s + 0xb4d0), length, x, y);
}