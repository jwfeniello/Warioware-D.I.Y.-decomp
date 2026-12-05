typedef unsigned char u8;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef void (*SkipFn)(u8 **);
typedef void (*MemberFn)(u8 *, u8 *);

extern "C" void target_0203c304(u8 *, int, int);
extern "C" void target_0200d814(u8 *);
extern "C" void target_0200d75c(u8 *, int, int, int, int, int);
extern "C" void target_0200d78c(u8 *, int, int, int, int, int, int);
extern "C" u8 *target_0203cccc(u8 *);
extern "C" int target_0203ceb8(u8 *, u8 *);
extern "C" int target_0203cedc(u8 *, u8 *);
extern "C" int target_0203ce5c(u8 *, u8 *);
extern "C" int target_0203cb10(u8 *, u8 *);
extern "C" int target_0203cba8(u8 *, u8 *);
extern "C" int target_0203ce38(u8 *, u8 *);
extern "C" int target_020011ec(u8 *);
extern "C" void target_01ff82f0(u8 *, int, int);
extern "C" void target_0203c3c8(u8 *, u8 *, int, int, u8 *, u8 *, u8 **, int);
extern "C" void target_0203c8e4(u8 *, int);
extern "C" void target_0203c970(u8 *);
extern "C" void target_02005ba4(u8 *, int);
extern "C" u8 target_020c1b1c[];
extern "C" u8 target_021a0a38[];

extern "C" void main_0203b6f4_usa_Function(u8 *self, u8 *item) {
  target_0203c304(self, item[0xbc], 1);
  target_0200d814(item + 0x24);
  target_0200d75c(item + 0x24, 0, -1, 0, 0, 0);
  target_0200d78c(item + 0x24, 8, -1, 0, 0, 0, 9);
  I32(item, 0xa4) = I32(target_020c1b1c, 0x38);
  I32(item, 0xa8) = I32(target_020c1b1c, 0x3c);

  u8 *p = target_0203cccc(self);
  for (int i = 0; i < item[0xbc]; i++) {
    ((SkipFn)I32(target_021a0a38, 4))(&p);
    while (*p == 0xd || *p == 0xa)
      p++;
  }

  u8 *base = self + 0xb4e0;
  int sb = I32(self, 0xb4dc);
  int ok = 1;
  if (target_0203ceb8(self, p)) {
    if (target_0203ce5c(self, base + sb * 3)) {
      if (sb >= 1)
        sb--;
    }
    if (!target_0203cb10(self, base + sb * 3))
      ok = 0;
    else if (I32(self, 0xb4dc) != sb)
      ok = 0;
  } else if (target_0203cedc(self, p)) {
    if (target_0203ce5c(self, base + sb * 3)) {
      if (sb >= 1)
        sb--;
    }
    if (!target_0203cba8(self, base + sb * 3))
      ok = 0;
    else if (I32(self, 0xb4dc) != sb)
      ok = 0;
  } else {
    u8 *dst = self + sb * 3;
    for (int k = 0; k < 3; k++)
      dst[0xb4e0 + k] = 0;
    for (int k = 0; k < target_020011ec(p); k++)
      dst[0xb4e0 + k] = p[k];
  }

  for (int i = 0; i < sb; i++) {
    if (target_0203ce38(self, base + i * 3)) {
      u8 *c = self + i * 3;
      c[0xb4e0] = 0x20;
      c[0xb4e1] = 0;
      c[0xb4e2] = 0;
    }
  }

  u8 *line = self + 0x138 + sb * 0x28;
  target_01ff82f0(line, 2, 2);
  p = base + sb * 3;
  target_0203c3c8(self, self + 0x7870 + sb * 0x170, 1, 0, line,
                  target_021a0a38, &p, 1);

  if (ok) {
    if (I32(self, 0xb4dc) < I32(self, 0xb4d8) - 1) {
      I32(self, 0xb4dc) = I32(self, 0xb4dc) + 1;
      target_0203c8e4(self, 0);
    }
  }

  u8 *obj = (u8 *)I32(self, 0x58);
  if (obj != 0 && I32(self, 0xb640) != 0) {
    int adj = I32(self, 0xb644);
    u8 *that = obj + (adj >> 1);
    MemberFn fn;
    if (adj & 1)
      fn = (MemberFn)I32(*(u8 **)that, I32(self, 0xb640));
    else
      fn = (MemberFn)I32(self, 0xb640);
    fn(that, self);
  }
  target_0203c970(self);
  target_02005ba4(self + 0x6d8, 0x13);
}
