typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))

extern "C" void target_02005ba4(void *, int);
extern "C" void target_02011960(void *, int, int);
extern "C" int target_0200eed4(void *);
extern "C" int target_0200eeec(void *);
extern "C" void target_0200f084(void *, int, int, int, int);
extern "C" void target_020346e8(void *, int);
extern "C" void target_021e3714(void *);
extern "C" void target_021e2bb4(void *);
extern "C" void target_021e39ac(void *, int);
extern "C" void target_021e3be4(void *, int);
extern "C" int target_021e2be8(void *, int);
extern "C" void target_021e30b0(void *);
extern "C" void target_021e40bc(void *);
extern "C" void target_0200ef44(void *, int, s16);
extern "C" u16 *target_020059b4(void *, int, int, int);
extern "C" u8 target_021e5260[];
extern "C" u8 target_020c97d8[];

extern "C" void ov007_021e05e8_usa_Function(u8 *self, u8 *obj) {
  int idx = obj[0xbc];
  if (idx != 0 && I32(self, 0xf360 + (idx - 1) * 12) == -1)
    return;
  int same = 0;
  if (I32(self, 0x11380) == idx)
    same = 1;
  if (!same || idx != 0)
    target_02005ba4(self + 0xf350, 0xe);
  I32(self, 0x11380) = idx;
  if (idx == 0)
    target_02011960(self + 0x4fb4, 0, 0);
  else
    target_02011960(self + 0x4fb4, 0, 1);
  int a = target_0200eed4(obj);
  int b = target_0200eeec(obj);
  target_0200f084(self + 0x4fb4, a, b, 8, 4);
  target_020346e8(self + 0x11f14, 0);
  target_021e3714(self);
  target_021e2bb4(self);
  I32(self, 0x11c40) = 0;
  I32(self, 0x11928) = 0;
  I32(self, 0x1192c) = 0;
  I32(self, 0x11930) = 0;
  I32(self, 0x1193c) = 0;
  I32(self, 0x11934) = I32(self, 0x1192c);
  I32(self, 0x11940) = 0;
  for (int i = 0; i < 6; i++)
    I32(self, 0x11944 + i * 4) = i;
  if (!same) {
    target_021e39ac(self, I32(self, 0x11380));
    target_021e3be4(self, U8(self, 0x11f3c));
  }
  if (target_021e2be8(self, I32(self, 0x11c44 + I32(self, 0x11c40) * 4))) {
    target_021e30b0(self);
    I32(self, 0x11f18) = (*(u8 **)(self + 0x11fb0))[0x100];
    int v = (*(u8 **)(self + 0x11fb0))[0x101];
    if (v == -1)
      v = 0x78;
    else
      v = v * 10 + 0x3c;
    I32(self, 0x11f1c) = v;
    target_021e40bc(self);
  }
  for (int i = 0; i < 10; i++) {
    int s = I32(self, 0xf368 + i * 12);
    if (s >= 0)
      U8(self, (i + 1) * 0x170 + 0x40c2) = s + 1;
  }
  int scroll = I32(self, 0x1192c);
  int base = I32(self, 0x11c44 + I32(self, 0x11c40) * 4);
  target_0200ef44(self + 0x872c, 0x7c,
                  (s16)((base - scroll / 16) * 16 + 0x5a - scroll % 16));
  if (idx != 0) {
    // The lookup routine also sees the adjusted y left in r3.
    int y = I32(target_021e5260, 0x10c) - 0x70;
    I32(obj, 0x74) = I32(target_021e5260, 0x108);
    I32(obj, 0x78) = y;
    I32(obj, 0x5c) = I32(target_021e5260, 0x18);
    I32(obj, 0x60) = I32(target_021e5260, 0x1c) - 0x70;
    I32(self, 0x11f54) = target_020059b4(target_020c97d8, 0, 0, y)[0];
    I32(self, 0x11f58) = target_020059b4(target_020c97d8, 0, 0, y)[1];
    I32(self, 0x11f74) = *(s16 *)(obj + 0x14);
    I32(self, 0x11f78) = *(s16 *)(obj + 0x16);
    u8 *slot = self + idx * 0x170 + 0x4000;
    slot[0xc2] = 0;
    // The sound call also sees the slot base left in r3.
    ((void (*)(void *, int, int, u8 *))target_02005ba4)(self + 0xf358, 0xee, 0,
                                                         slot);
  }
}
