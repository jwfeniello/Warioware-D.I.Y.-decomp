typedef unsigned char u8;
typedef unsigned short u16;
struct Path22 {
  char path[22];
};
struct Path23 {
  char path[23];
};
struct Path21 {
  char path[21];
};
extern "C" {
extern Path22 target_0224ea18, target_0224ec09;
extern Path23 target_0224ea2e, target_0224ec1f;
extern Path21 target_0224ebf4;
extern u8 target_022511dc[], target_022511f4[], target_022513f4[],
    target_02251408[], target_02251420[], target_02251438[], target_02255708[],
    target_0225574c[];
typedef void (*Load)(void *, int, int);
void target_02091e44(void *, int, int);
void target_02091c04(void *, int, int);
void target_020918d8(void *, int, int);
void target_02091ea4(void *, int, int);
void target_0209182c(void *, int, int);
void target_02091c64(void *, int, int);
void target_02229e60(void *, Load);
void *target_02229e00(void *);
u8 *target_02241f84(void *, int, int);
void target_02214378(void *);
void target_020956d8(void *, void *, int);
void target_02093e28(void *, int);
void target_02242078(void *);
void target_0223b810(u8 *);
void target_0223b89c();
}
extern "C" void ov030_0222fa8c_usa_InitGraphicsPalette() {
  u8 *src;
  u8 *dst;
  int i;
  u8 *palette;
  Path22 first = target_0224ea18;
  Path23 second = target_0224ea2e;
  unsigned settings[5];
  target_02229e60(target_022511dc, target_02091e44);
  target_02229e60(target_022511f4, target_02091c04);
  *(u8 **)(target_02255708 + 4) =
      target_02241f84(target_02229e00(&second), 0, 4);
  palette = target_02241f84(target_02229e00(&first), 0, 4);
  target_02214378(settings);
  if (*(unsigned long long *)settings == 0) {
    src = palette + 0xc0;
    dst = palette + 0x40;
    for (i = 0; i < 2; i++, src += 32, dst += 32)
      target_020956d8(src, dst, 32);
  }
  target_02093e28(palette, 512);
  target_0209182c(palette, 0, 512);
  target_02242078(palette);
  *(volatile u16 *)0x4001008 = (*(volatile u16 *)0x4001008 & ~3) | 3;
  *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & ~3) | 3;
  *(volatile u16 *)0x400000a = (*(volatile u16 *)0x400000a & ~3) | 3;
  *(volatile u16 *)0x400000c = (*(volatile u16 *)0x400000c & ~3) | 3;
}
