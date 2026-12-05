typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S8(p, o) (*(s8 *)((u8 *)(p) + (o)))

extern "C" int target_021ec084(void *);
extern "C" void target_021e973c(void *);
extern "C" u16 *target_02005950(void *, int);
extern "C" int target_021e6d90(void *, int);
extern "C" int target_020b3f68(int, int);
extern "C" void target_021de4e0(int *, int, int);
extern "C" void target_021ea40c(void *);
extern "C" void target_021eb4fc(void *);
extern "C" void target_0200d814(void *);
extern "C" void target_0200d75c(void *, int, int, int, int, int);
extern "C" void target_021eb22c(void *, int);
extern "C" void target_021eb994(void *, int, int, int, int, int);
extern "C" void target_02005ba4(void *, int);
extern "C" void target_02005bbc(void *, int);
extern "C" void target_02005be0(void *, int);
extern "C" int target_021ec028(void *, int, int);
extern "C" void target_021e81bc(u8 *, u8 *);
extern "C" void target_021ebb68(void *, int, int, int, int);
extern "C" void target_021eb550(void *, int);
extern "C" void target_021e9fbc(void *);
extern "C" void target_021e01e4(void *);
extern "C" void target_021e9894(void *);
extern "C" void target_021eaf3c(void *);
extern "C" void target_021ea7ec(void *);
extern "C" void target_021eac94(void *);
extern "C" u8 target_020c97d8[];
extern "C" int target_021a2c48;
extern "C" u8 *target_021a2c50;
extern "C" int target_021a2bac;

#define BASE() (target_021a2c50 + target_021a2bac * 0x114)

extern "C" void ov018_021e7b4c_usa_Function(u8 *self, u8 *p) {
  if (target_021ec084(self) != 0)
    return;
  if (self[0x4b8d] & 0x40)
    return;
  if (self[0x2b771] != 0)
    return;
  self[0x2b771] = 1;
  if (I16(self, 0x26c2) == 0)
    target_021e973c(self);
  int id = p[0x1e];
  int py = I16(p, 0x10);
  u16 *hp = target_02005950(target_020c97d8, id);
  int x = (s16)(*hp - py);
  int y = target_021e6d90(p, id);
  int L[5]; // L[4] stands in for the r3 slot of the retail push
  L[2] = target_020b3f68(x + 0x60, 0xc);
  target_021de4e0(&L[2], 0, 0xf);
  L[3] = L[2];
  int r7 = I32(self, 0x2b74c) + L[2];
  target_021de4e0(&L[3], 0, 0x1f);
  if (target_021a2c48 != 4) {
    L[1] = target_020b3f68(0x4a - y, 6);
    target_021de4e0(&L[1], 0, 0x18);
    int row = L[1];
    int mode = I16(self, 0x26c2);
    int r8 = row;
    int old = S8(BASE() + target_021a2c48 * 32 + r7, 7);
    if (mode == 0) {
      I32(self, 0x2b754) = r7;
      target_021ea40c(self);
      target_021eb4fc(self);
      S8(BASE() + target_021a2c48 * 32 + I32(self, 0x2b754), 7) = r8;
      u8 *ent = self + 0xb08c + I32(self, 0x2b754) * 0x170;
      I32(self, 0x2b758) = (s32)ent;
      I16(ent, 0x16) = -r8 * 6 + 0x48;
      if (old != -1) {
        target_0200d814((u8 *)I32(self, 0x2b758) + 0x24);
        target_0200d75c((u8 *)I32(self, 0x2b758) + 0x24, 0, -1, 0,
                        (s16)((r8 - old) * 6), 4);
        target_0200d75c((u8 *)I32(self, 0x2b758) + 0x24, 8, -1, 0, 0, 0);
      }
      target_021eb22c(self, r8);
      target_021eb994(self, 0xb, target_021a2c48, r8, 0, 0);
    } else if (mode == 1) {
      if (r8 == old) {
        target_02005ba4(self + 0x2347c, 0x57);
        if (self[0x2b770] == 0) {
          target_021e973c(self);
          self[0x2b770] = 1;
        }
        S8(BASE() + target_021a2c48 * 32 + r7, 7) = -1;
      }
      target_02005bbc(self + 0x23484, 0x56);
    }
  } else {
    L[0] = target_020b3f68(0x4e - y, 0xb);
    target_021de4e0(&L[0], 0, 0xd);
    int row = L[0];
    int sb = row;
    int r = target_021ec028(self, r7, sb);
    int mode = I16(self, 0x26c2);
    if (mode == 0) {
      if (r == -1) {
        I32(self, 0x2b754) = -1;
        return;
      }
      u8 *q = BASE() + 7 + 0x80;
      target_021e81bc(q + r * 32 + r7, q + r7);
      I32(self, 0x2b754) = r7;
      target_021ea40c(self);
      target_021eb4fc(self);
      S8(BASE() + I32(self, 0x2b754), 0x87) = sb;
      u8 *ent = self + 0xb08c + I32(self, 0x2b754) * 0x170;
      I32(self, 0x2b758) = (s32)ent;
      I16(ent, 0x16) = -sb * 0xb + 0x48;
      target_021ebb68(self, 0xf, sb, 0, 0);
      I32(self, 0x2b764) = 0;
    } else if (mode == 1) {
      int found = 0;
      for (int i = 0; i < 4; i++) {
        if (sb != -1 && sb == S8(BASE() + r7 + i * 32, 0x87)) {
          if (self[0x2b770] == 0) {
            target_021e973c(self);
            self[0x2b770] = 1;
          }
          found = 1;
          S8(BASE() + r7 + i * 32, 0x87) = -1;
        }
      }
      if (found) {
        target_02005ba4(self + 0x2347c, 0x57);
        target_021eb550(self, r7);
      }
      target_02005bbc(self + 0x23484, 0x56);
    }
  }
  if (I16(self, 0x26c2) == 2) {
    target_021eb4fc(self);
    int st = I32(self, 0x2b744);
    if (st == 1 || st == 3) {
    } else if (st == 2) {
      int cx = x + 0x60;
      int cy = y + 0x4c;
      if (cx >= I32(self, 0x2bf00) && cx <= I32(self, 0x2bf08) &&
          cy >= I32(self, 0x2bf04) && cy <= I32(self, 0x2bf0c)) {
        I32(self, 0x2bef8) = x;
        I32(self, 0x2befc) = y;
        I32(self, 0x2b744) = 3;
        target_02005bbc(self + 0x23484, 0x32);
      } else {
        target_021e9fbc(self);
        target_021eb4fc(self);
        I32(self, 0x2b774) = 0;
        target_021e01e4(self);
      }
    } else {
      self[0x2b769] = 1;
      I32(self, 0x2bf18) = target_021a2c48;
      I32(self, 0x2b744) = 1;
      I32(self, 0x2bef8) = x;
      I32(self, 0x2befc) = y;
      int v = target_020b3f68(I32(self, 0x2bef8) + 0x60, 0xc);
      I32(self, 0x2bf00) = v * 0xc;
      I32(self, 0x2bf08) = v * 0xc + 0xc;
      I32(self, 0x2bf04) = 0;
      I32(self, 0x2bf0c) = 0x98;
      I32(self, 0x2bf10) = 0;
      I32(self, 0x2bf14) = 0;
      target_021e9894(self);
      target_021ea40c(self);
      target_021eb4fc(self);
      target_021eaf3c(self);
      target_02005be0(self + 0x23484, 0);
      target_02005bbc(self + 0x23484, 0x2f);
    }
  }
  target_021ea7ec(self);
  target_021eac94(self);
}
