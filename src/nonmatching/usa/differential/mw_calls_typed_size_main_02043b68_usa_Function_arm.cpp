typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

typedef void (*Method)(void *, int);

extern "C" {
extern u8 target_021a0b48[];
void target_02008e20(void *, int);
void target_01ff87cc(void *, int, int);
void target_0200906c(void *, int, int, int, int, void *, int, int);
void target_02009770(void *, int, int, int, int, int);
int target_0200967c(void *, int, int);
void target_020094f0(void *, int, int, int);
void target_02008ec0(void *, int, int, int, int, int);

void main_02043b68_usa_Function(u8 *obj, int pos) {
  u8 *bg = target_021a0b48;
  bg[0x10] = 1;
  target_02008e20(bg, 0);
  if (pos < 0) {
    Method m = (*(Method **)(obj + 0x50))[1];
    m(obj + 0x3c, 2);
    target_01ff87cc(obj, 0x26, 0x200);
    return;
  }
  int wide = U8(obj, 0xcd) != 0;
  int x0 = wide ? 0 : 5;
  int len = wide ? 0x1e : 0x17;
  int pad = wide ? 1 : 3;
  target_0200906c(bg, x0, 0x13, U16(obj, 0x32), U16(obj, 0x34), obj + 0x28, 0, 0);
  int x = x0 + pad;
  target_02009770(bg, x, 0x14, 0xd010, len, 3);
  int right = pad + x0 + len;
  target_020094f0(bg, pos + x + 1, 0x13, target_0200967c(bg, right - 1, 0x13));
  target_020094f0(bg, pos + x + 1, 0x17, target_0200967c(bg, right - 1, 0x17));
  for (int i = 0; i < 5; i++)
    target_020094f0(bg, pos + x + 2, i + 0x13, target_0200967c(bg, right, i + 0x13));
  int c = pos + x + 3;
  if (0x20 - c != 0)
    target_02008ec0(bg, c, 0x13, 0x20 - c, 5, 0);
}
}
