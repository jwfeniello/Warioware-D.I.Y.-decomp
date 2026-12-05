typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef void (*Method)(void *, int);

extern "C" {
int target_020263b8(void);
int target_0200c3cc(void *, int);
void target_021fc71c(void *, int, int);
void target_0220185c(void *, int, int, int);
// Copies a 0x13-byte record; the size and index are still in r2/r3.
void target_020956d8(void *, void *, int, int);
void target_0209561c(void *, int, int);
u64 target_02026614(int, int, int, int);
void target_021fa784(void *, int);
void target_0203b250(int, int, int, int, int);
void target_02202bcc(void *, u8 *, int, int, int, int, int, int);
void target_021f8598(void *, int);
void target_0200ea20(void *, int);
void target_021e3bf0(void *);
void target_020b18dc(void *, int);
void target_020265e0(void *, u32, u32);
int target_02203820(void *);
int target_020ab40c(const char *);
void target_020b1ab8(void *, int, int, const char *, const char *, char);
void *target_021e3c0c(void *);
void target_02201974(void *, void *, int, int, int, int);
void target_020b18b4(void *);
void target_01ff87cc(void *, int, int);
extern u8 target_021a2760[];
extern u8 target_02204fa0[];
extern char target_022084d8[];
extern int target_021a2bc8;
extern int target_021a2b84;
extern u8 *target_021a2b90;
}

extern "C" void ov005_021f8690_usa_Function(u8 *self, int show, int quiet,
                                             int skip) {
  if (skip != 0)
    return;
  int h = target_020263b8();
  if (show) {
    target_021fc71c(self, target_0200c3cc(target_021a2760, 0x70014), 0);
    I32(self, 0x28d5c) = I32(target_02204fa0, 0x108);
    I32(self, 0x28d60) = I32(target_02204fa0, 0x10c);
    target_0220185c(self, 1, 1, 0);
    I32(self, 0x28d64) = I32(target_02204fa0, 0x468);
    I32(self, 0x28d68) = I32(target_02204fa0, 0x46c);
    target_0220185c(self, 2, 1, 0);
    self[0x4c6c] |= 0x80;
    self[0x4ddc] |= 0x80;
    if (quiet) {
      int off = target_021a2b84 + target_021a2bc8 * 5;
      u8 *g = target_021a2b90;
      if (g[off + 0x69a] != 0)
        target_020956d8(g + 0x2e4 + off * 0x13, g + 0x730, 0x13, off);
      else
        target_0209561c(g + 0x730, 0, 0x13);
    }
    int off = target_021a2b84 + target_021a2bc8 * 5;
    int has = 0;
    if (target_021a2b90[off + 0x69a] != 0 && target_02026614(h, off, target_021a2bc8, target_021a2b84) != 0)
      has = 1;
    target_021fa784(self, has ? 0x15 : 0x14);
    target_0203b250(I32(self, 0x22bd8), 0, 9, 0x76, 0x34);
    int n = I32(self, 0x4de0);
    target_02202bcc(self, target_021a2b90 + 0x730, I32(target_02204fa0, 0x460),
                    I32(target_02204fa0, 0x464) - 0x70,
                    I32(target_02204fa0, 0x458),
                    I32(target_02204fa0, 0x45c) - 0x70, n <= 0, n > 0);
    target_021f8598(self, 1);
    I32(self, 0x28d44) = I32(target_02204fa0, 0x450);
    I32(self, 0x28d48) = I32(target_02204fa0, 0x454);
    if (has) {
      // r2/r3 are leftovers: the comparator counts them as read through the
      // tail branch to 0x02021ea0.
      u64 v = target_02026614(h, off, I32(target_02204fa0, 0x450),
                              I32(target_02204fa0, 0x464) - 0x70);
      u8 *obj = self + 0x28c00;
      Method *vt = *(Method **)(self + 0x28c14);
      vt[1](obj, 0);
      u8 str[12];
      char digits[16];
      target_021e3bf0(str);
      target_020b18dc(str, 0xf);
      target_020265e0(digits, (u32)v, (u32)(v >> 32));
      for (int i = 0; i < 12; i++) {
        if (i % 4 == 0 && i != 0) {
          int len = target_02203820(str);
          target_020b1ab8(str, len, 0, target_022084d8,
                          target_022084d8 + target_020ab40c(target_022084d8),
                          0);
        }
        char c[1];
        c[0] = digits[i];
        int len = target_02203820(str);
        target_020b1ab8(str, len, 0, c, c + 1, 0);
      }
      target_02201974(self, target_021e3c0c(str), 0xa4, 0x15, 0x48, 1);
      target_020b18b4(str);
      target_02201974(self, (void *)target_0200c3cc(target_021a2760, 0x700a3),
                      0x9b, 0x15, 0x60, 1);
      target_01ff87cc(self + 0x28bd8, 0x16, 0x20);
    }
  } else {
    target_021f8598(self, 0);
    self[0x4c6c] &= ~0x80;
    self[0x4ddc] &= ~0x80;
    if (!quiet) {
      target_0200ea20((void *)I32(self, 0x22bd8), 0);
      target_021fa784(self, 0xa);
      target_0220185c(self, 2, 0, 1);
    }
  }
  target_0200ea20(self + 0x6e74, show == 0);
}

