typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

typedef void (*MemberFn)(u8 *, u8 *);
typedef void (*TextFn)(u8 *);

extern "C" u8 *target_020b6384(u8 *, void *, void *, int);
extern "C" void target_0200aa2c(u8 *, int);
extern "C" int target_0203cd60(u8 *);
extern "C" int target_0203cdd0(u8 *);
extern "C" void target_0203c5c4(u8 *, u8 *);
extern "C" void target_02005ba4(u8 *, int);
extern "C" int target_0203ce5c(u8 *, u8 *);
extern "C" u8 target_020c0544[];
extern "C" u8 target_020c0588[];
extern "C" u8 target_021a0a38[];

// Calls the pointer-to-member callback stored at self+off on the object at self+0x58.
#define CALL_MEMBER(self, off)                                                 \
  do {                                                                         \
    u8 *obj = (u8 *)I32(self, 0x58);                                           \
    if (obj != 0 && I32(self, off) != 0) {                                     \
      int adj = I32(self, (off) + 4);                                          \
      u8 *that = obj + (adj >> 1);                                             \
      MemberFn fn;                                                             \
      if (adj & 1)                                                             \
        fn = (MemberFn)I32(*(u8 **)that, I32(self, off));                      \
      else                                                                     \
        fn = (MemberFn)I32(self, off);                                         \
      fn(that, self);                                                          \
    }                                                                          \
  } while (0)

extern "C" void main_0203bc80_usa_Function(u8 *self, u8 *obj) {
  if (obj != 0)
    obj = target_020b6384(obj, target_020c0544, target_020c0588, -1);
  target_0200aa2c(obj + 0xc8, (s16)(S16(self, 0xb628) + 1));

  for (int i = 0; i < I32(self, 0xb4d8); i++) {
    if (self[0xb4e0 + i * 3] == 0) {
      self[0xb4e0 + i * 3] = 0x20;
      self[0xb4e0 + i * 3 + 1] = 0;
      self[0xb4e0 + i * 3 + 2] = 0;
    }
  }

  if (self[0xb626] == 0 && target_0203cd60(self)) {
    if (target_0203cdd0(self) && ((self[0xaf30] >> 3) & 1) &&
        I32(self, 0xb648) != 0) {
      ((TextFn)I32(self, 0xb648))(self + 0xb4e0);
    } else {
      for (int i = 0; i < 0x24; i++)
        for (int j = 0; j < 3; j++)
          self[0xb4e0 + i * 3 + j] = self[0xb54c + i * 3 + j];
    }
    target_0203c5c4(self, target_021a0a38);
    target_02005ba4(self + 0x6d8, 7);
    CALL_MEMBER(self, 0xb640);
    return;
  }

  for (int i = 0; i < 0x24; i++)
    for (int j = 0; j < 3; j++)
      self[0xb5b8 + i * 3 + j] = self[0xb4e0 + i * 3 + j];
  self[0xb624] = 1;
  self[0x20] |= 0x80;
  target_02005ba4(self + 0x6d8, 7);

  u8 *saved = self + 0xb5b8;
  int k;
  for (k = 0; k < I32(self, 0xb4d8); k++) {
    if (!target_0203ce5c(self, saved + k * 3))
      break;
  }
  if (I32(self, 0xb4d0) == 0 && k != I32(self, 0xb4d8)) {
    if (k != 0) {
      int i;
      u8 *src = self + k * 3;
      for (i = 0; i < I32(self, 0xb4d8) - k; i++)
        for (int j = 0; j < 3; j++)
          self[0xb5b8 + i * 3 + j] = src[0xb5b8 + i * 3 + j];
      for (; i < I32(self, 0xb4d8); i++)
        for (int j = 0; j < 3; j++)
          self[0xb5b8 + i * 3 + j] = 0;
    }
    for (int i = I32(self, 0xb4d8) - 1; i >= 0; i--) {
      if (!target_0203ce5c(self, saved + i * 3))
        break;
      for (int j = 0; j < 3; j++)
        self[0xb5b8 + i * 3 + j] = 0;
    }
  }
  CALL_MEMBER(self, 0xb630);
}
