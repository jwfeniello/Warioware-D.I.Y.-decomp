typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" void target_0200fef8(u8 *);
extern "C" void target_02045a5c(u8 *, int, int);
extern "C" int target_020059d8(void *);
extern "C" void target_02005ba4(void *, int);
extern "C" void target_0200ea20(void *, int);
extern "C" int target_02044aac(u8 *);
extern "C" int target_02045cd4(u8 *);
extern "C" void target_020431e0(void *, int, int);
extern "C" void target_0200ba7c(void);
extern "C" int target_02042ebc(s8 *, s8 *, void *, void *, void (*)(void));
extern "C" void target_02044e04(u8 *, void *);
extern "C" void target_02044d8c(u8 *);
extern "C" void target_0200bf04(void *, int, int, int, s8 *, void (*)(void), int);
extern "C" int target_0200b678(void *, int, s8 *, int);
extern "C" void target_02044bc4(u8 *, int);
extern "C" void target_02045a08(u8 *, int, int);
extern "C" u8 target_020c97d8[];
extern "C" u8 target_020c975c[];
extern "C" u8 target_021a0a38[];
extern "C" s16 target_020b80f0[];

extern "C" void main_02044578_usa_Function(u8 *self) {
  s8 buf[0x20];
  target_0200fef8(self);
  u8 *f = self + 0x1000;
  u8 flags = f[0x400];
  if (flags & 1)
    return;
  if (flags & 2) {
    if ((s8)f[0x3f1] < (int)f[0x3f2]) {
      f[0x3f1] = (s8)f[0x3f1] + 2;
      if ((s8)f[0x3f1] > (s8)f[0x3f2])
        f[0x3f1] = f[0x3f2];
      target_02045a5c(self, f[0x3f5], f[0x3f1]);
      return;
    }
  } else {
    if ((s8)f[0x3f1] > 0) {
      f[0x3f1] = 0;
      target_02045a5c(self, f[0x3f5], 0);
      return;
    }
  }
  if (target_020059d8(target_020c97d8) != 0 || (I32(target_020c975c, 4) & 1)) {
    if (!(f[0x400] & 0x10)) {
      f[0x400] |= 0x20;
    } else {
      target_02005ba4(self + 0xc0, 0x19);
      f[0x400] &= ~0x10;
      target_0200ea20(self + 0x7a8, 0);
    }
  }
  flags = f[0x400];
  if (flags & 0x10) {
    f[0x400] = flags & ~0x20;
    return;
  }
  if (I32(f, 0x3e8) >= 0) {
    I32(f, 0x3e8)--;
    return;
  }
  if (I32(f, 0x3ec) >= 0) {
    if (flags & 0x20) {
      I32(f, 0x3ec) = 0;
    } else {
      I32(f, 0x3ec)--;
      return;
    }
  }
  if (target_02044aac(self) != 0)
    return;
  flags = f[0x400];
  if ((flags & 8) && f[0x3f3] < 0x18) {
    f[0x400] = flags & ~0x20;
    f[0x3f3]++;
    int r = target_02045cd4(self);
    target_020431e0(self + 0x178, r, f[0x3f2] * 8 - 0x10);
    return;
  }
  if (f[0x400] & 4)
    return;
  if (I32(f, 0x394) == 0)
    return;
outer : {
  s8 *p = (s8 *)(I32(f, 0x394) + I32(f, 0x3e4));
  if (p == 0 || *p == 0) {
    f[0x400] |= 4;
    goto tail;
  }
  while (!(f[0x400] & 4)) {
    U16(self, 0x1368) = 0xffff;
    f[0x38c] = 0;
    I32(f, 0x3e4) += target_02042ebc(p, buf, self + 0x13f4, self + 0x1368, target_0200ba7c);
    if (U16(self, 0x1368) != 0xffff)
      target_02044e04(self, self + 0x1368);
    if (f[0x38c] == 0) {
      if (!(buf[0] == 10 && S16(self, 0x13fc) == S16(self, 0x13fa)))
        break;
    }
    p = (s8 *)(I32(f, 0x394) + I32(f, 0x3e4));
    if (p == 0 || *p == 0)
      f[0x400] |= 4;
  }
  if (U16(self, 0x1368) == 0xffff) {
    s8 c = buf[0];
    if (c == 0) {
      f[0x400] |= 4;
      goto tail;
    }
    if (c == 10) {
      target_02044d8c(self);
      goto check;
    }
    int y = S16(self, 0x13fe);
    if (y >= 0x14)
      goto tail;
    target_0200bf04(self + 0x190, S16(self, 0x13fc) + 8, y + 4, f[0x3f4], buf, target_0200ba7c, 0);
    int w = target_0200b678(target_021a0a38, 2, buf, 0);
    S16(self, 0x13fc) = S16(self, 0x13fc) + w;
    if (f[0x400] & 0x20)
      I32(f, 0x3ec) = 0;
    else
      I32(f, 0x3ec) = f[0x3f0];
  }
tail:
  if (I32(f, 0x3e0) < 0 && !(f[0x400] & 8) && !(f[0x400] & 0x10) && I32(f, 0x3e8) < 0 &&
      I32(f, 0x3ec) < 0 && target_02044aac(self) == 0) {
  check:
    flags = f[0x400];
    if ((flags & 0x20) && !(flags & 4))
      goto outer;
  }
}
  if (I32(f, 0x3e0) >= 0) {
    target_02044bc4(self, I32(f, 0x3e0));
    return;
  }
  if (I32(f, 0x3ec) >= 0) {
    if (f[0x3f8] > 1)
      f[0x3f8] = 0;
    if (f[0x3f8] == 0) {
      u8 *q = self + 0x13f6 + f[0x3f5];
      u8 v = *q;
      if (v <= 3)
        *q = v ^ 1;
      target_02045a08(self, f[0x3f5], self[0x13f6 + f[0x3f5]]);
      target_02005ba4(self + 0xc0, target_020b80f0[f[0x3f5]]);
    }
    f[0x3f8]++;
  } else {
    f[0x3f8] = 0;
    self[0x13f6 + f[0x3f5]] &= ~1;
    target_02045a08(self, f[0x3f5], self[0x13f6 + f[0x3f5]]);
  }
}
