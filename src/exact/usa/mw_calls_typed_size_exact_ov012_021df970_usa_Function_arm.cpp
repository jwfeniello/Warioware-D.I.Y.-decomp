typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef void (*VFunc)(void *, s32);
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(s32); virtual void v3(s32); };

extern "C" {
void target_02038cf0(void *);
void target_02034728(void *, s32);
void target_021e904c(void *);
void target_020346e8(void *, int);
void target_021e2acc(void *, int);
void target_02011960(void *, int, int);
void target_0200ea20(void *, int);
void target_021e9bf4(void *, int, int, int);
void target_021e9cc0(void *, int, int);
void target_0200aa2c(void *, int);
void target_0200d814(void *);
void target_0200d730(void *, int, int);
void target_02038d04(void *);
void target_02038d8c(void *);
void target_020378f8(void *, int, s32);
int target_0200aa84(void *);
void target_01ff87fc(void *, int, u32, int, int);
void target_02039d4c(void *, int);

extern u8 *target_021cb850;
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define VBASE() (self + *(s32 *)(*(u8 **)self - 0xc))
#define VARG() (*(s32 *)(VBASE() + 0x1c))
#define POS W(0x1e844)
#define STEP W(0x1e820)

extern "C" void ov012_021df970_usa_Function(u8 *self) {
  u8 **gp = &target_021cb850;
  int alt = (*gp)[0xe605] == 1 ? 1 : 0;
  target_02038cf0(self);
  if (*(s16 *)(self + 0x296a) == 1) {
  switch (W(0x1e81c)) {
  case 1: {
    target_02034728(self + 0x1e838, VARG());
    target_021e904c(self);
    if (B(0x1e850) == 0) {
      goto end;
    }
    if (POS == 0x20) {
      target_020346e8(self + 0x1e838, 0);
      int n = ++STEP;
      if ((n == 1 && alt == 0) || (n == 2 && alt != 0)) {
        STEP = 0;
        target_021e2acc(self, 0);
        goto end;
      }
    }
    {
      s32 v = POS;
      if (v % 4 == 0) {
        s32 q = v / 4;
        if (q >= 0 && q < 8) {
          if (alt == 0 || STEP == 0) {
            target_02011960(self + 0x15de4 + (q + 1) * 0x170, 0, 2);
          } else {
            target_02011960(self + 0x16bac + (q + 1) * 0x170, 0, 2);
          }
        }
      }
    }
    if (POS < 0) {
      goto end;
    }
    {
      int found = 0;
      int i;
      u8 *tbl = *gp + 0xb961;
      for (i = 0; i < 4; i++) {
        target_0200ea20(self + 0x1152c + (i + 0x2c) * 0x170, 0);
        int v = *(s8 *)(tbl + i * 32 + POS);
        if (v != -1) {
          found = 1;
          target_021e9bf4(self, i + 0xb, i, v);
          *(s16 *)(self + i * 0x170 + 0x15480) = POS * 6 + 0x23;
          target_0200ea20(self + 0x1152c + (i + 0x2c) * 0x170, 1);
          target_02011960(self + 0x1152c + (i + 0x2c) * 0x170, 0, 0);
        }
      }
      target_0200ea20(self + 0x15a2c, 0);
      for (i = 0; i < 4; i++) {
        int v = *(s8 *)(POS + (tbl + i * 32) + 0x80);
        if (v != -1) {
          found = 1;
          target_021e9cc0(self, 0xf, v);
          *(s16 *)(self + 0x15a40) = POS * 6 + 0x23;
          target_0200ea20(self + 0x15a2c, 1);
          target_02011960(self + 0x15a2c, 0, 0);
        }
      }
      if (found) {
        target_0200aa2c(self + 0x115f4, 0x75);
        target_0200d814(self + 0x11550);
        target_0200d730(self + 0x11550, 0, -1);
        target_0200d730(self + 0x11550, 9, 0x74);
      }
    }
  }
  }
  }
end:
  {
    ((VObj *)(self + 0x38))->v3(VARG());
  }
  target_02038d04(self);
  target_02038d8c(self);
  target_020378f8(self, 0x20, VARG());
  int tile = target_0200aa84(self + 0xe28c) << 7;
  u32 pal = ((u32)W(0x44) >> 14 & 0xf) << 10;
  target_01ff87fc(self + 0x2640, 0x38, pal, tile, 0x400);
  target_01ff87fc(self + 0x2640, 0x38, pal, tile + 0x400, 0x400);
  if (W(0x1de94) == 0) {
    target_02039d4c(self, 0);
  }
}
