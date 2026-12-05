typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define TILE_OFS(v) (((v) % 8) * 32 + ((v) / 8) * 0x400)

typedef void (*BlitFn)(void *, void *, int, int, int, int, int, u32);

extern "C" {
void target_01ff8488(void *, int, void *, int, void *);
void target_01ff8398(void *, int);
void target_01ff83b0(void *, int, int, int);
void target_02043444(void *, void *, int, int, int, int, int, u32);
void target_020434c4(void *, void *, int, int, int, int, int, u32);
int target_0200aa84(void *);
void target_020087c8(int, void *, int, void *, int);

void main_02045a5c_usa_Function(u8 *obj, int dir, u32 n) {
  target_01ff8488(obj + 0x100, 0, PTR(obj, 0xdc), 0, PTR(obj, 0xe0));
  if (n <= 1) {
    target_01ff8398(obj + 0x100, 0);
  } else {
    u8 *src = PTR(obj, 0xdc);
    u8 *dst = PTR(obj, 0x104);
    int a2, a3, a4;
    int a5 = 0, a6 = 0x8e0;
    BlitFn fn;
    int i;
    if (dir == 0) {
      for (i = 2; (int)(n - 1) < i * 8; i--)
        target_01ff83b0(obj + 0x100, i << 10, 0, 0x400);
      int a = n - 1, b = n - 2;
      a2 = 0;
      a3 = TILE_OFS(a);
      a4 = TILE_OFS(b);
      fn = target_02043444;
    } else {
      for (i = 0; (int)(n - 1) < (2 - i) * 8; i++)
        target_01ff83b0(obj + 0x100, i << 10, 0, 0x400);
      int a = 0x18 - (int)(n - 1), b = 0x18 - (int)n;
      a2 = TILE_OFS(b);
      a3 = 0x8e0;
      a4 = TILE_OFS(a);
      fn = target_020434c4;
    }
    for (i = 0; i < 4; i++) {
      fn(dst, src, a2, a3, a4, a5, a6, n);
      a2 += 0x100;
      a3 += 0x100;
      a4 += 0x100;
      a5 += 0x100;
      a6 += 0x100;
    }
  }
  u8 *d = PTR(obj, 0x104);
  target_020087c8(0x28, d, target_0200aa84(obj + 0x700) << 7, PTR(obj, 0x108), 0);
}
}
