typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned u32;
typedef unsigned short u16;
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a2760[];
extern u8 target_021a2d24[];
extern u8 target_021f0db8[];
extern u8 target_021f0dc8[];
extern u8 target_021f0ddc[];
extern u8 target_021f0df0[];
extern u8 target_021f0e08[];
extern u8 target_021f0e28[];
extern u8 target_021f0e48[];
extern u8 target_021f0e5c[];
extern u8 target_021f0e70[];
extern u8 target_021f0e84[];
extern u8 target_021f0e98[];
extern u8 target_021f0eac[];
extern u8 target_021f0ec0[];
extern u8 target_021f0ed8[];
extern u8 target_021f0ef0[];
extern u8 target_021f0f08[];
extern u8 target_021f0f1c[];
extern u8 target_021f0f30[];
extern u8 target_021f0f4c[];
extern u8 target_021f0f64[];
extern u8 target_021f0f7c[];
extern u8 target_021f0f98[];
extern u8 target_021f0fb4[];
extern u8 target_021f0fd0[];
extern u8 *target_021ed2d8[];
extern u8 *target_021ed358[];
extern u8 target_021a2b5c, target_021a2b71;
extern short target_021a2b76;
int target_02007eb0(int);
u8 *target_0200c3cc(u8 *, int);
void target_01ff8540(u8 *, u8 *, int, int), target_0200136c(u8 *),
    target_02005f30(u8 *, int), target_0200604c(u8 *, int),
    target_02007a58(u8 *, u8 *, int), target_02008154(int),
    target_020088e0(int, u8 *, int, int), target_02008d08(u8 *, int),
    target_02008ddc(u8 *, int, int), target_02008fac(u8 *, int, u8 *),
    target_02008fe0(u8 *, int, int, u8 *),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02009b20(u8 *), target_02009b8c(u8 *), target_02043688(u8 *),
    target_02043aa0(u8 *, int), target_02043ae4(u8 *, u8 *),
    target_021e42a4(u8 *, int);
}

extern "C" void ov004_021dff88_usa_LoadMenuBackgroundAssets(u8 *s, int mode) {
  u8 *palettes = target_021a0a6c;
  u8 *layers = target_021a0ad0;
  s32 pageIndex;
  s32 row;
  u32 rowHeight;

  target_02008154(0x14);
  target_02008154(0x24);
  target_02009b20(layers);
  target_02009b8c(layers);
  target_0200136c(target_021f0db8);
  switch (mode) {
  default:
    return;
  case 0:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0dc8,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0ddc,
                    0);
    target_020088e0(0x24, target_021f0df0, 0, 1);
    if (*(u8 *)(target_021a2d24 + 0x2B23) != 0) {
      target_020088e0(0x17, target_021f0e08, 0, 1);
    } else {
      target_020088e0(0x17, target_021f0e28, 0, 1);
    }
    target_02008ddc(layers + 0x3C, 1, 1);
    target_02009b8c(layers);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x4C) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2C50);
    if (*(u8 *)(target_021a2d24 + 0x2B23) != 0) {
      target_02008fac(layers + 0x3C, 0, s + 0x2C78);
    } else {
      target_02008fac(layers + 0x3C, 0, s + 0x2C64);
    }
    target_021e42a4(s, target_021a2b5c);
    target_0200604c(target_020ca010, 0xD);
    target_02005f30(target_020ca010, 0x152);
    return;
  case 2:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0e48,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0e5c,
                    0);
    target_020088e0(0x24, target_021f0e70, 0, 1);
    target_020088e0(0x14, target_021f0e84, 0, 1);
    target_020088e0(0x15, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2D04);
    target_02008fac(layers, 0, s + 0x2D18);
    target_0200604c(target_020ca010, 0xE);
    target_02005f30(target_020ca010, 0x153);
    return;
  case 3:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0e48,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0e5c,
                    0);
    target_020088e0(0x24, target_021f0e70, 0, 1);
    target_020088e0(0x25, target_021f0e70, 0, 1);
    target_020088e0(0x14, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2D2C);
    if ((*(u8 *)(s + 0x2B39) == 0) && (*(u8 *)(s + 0x2B3A) == 0)) {
      pageIndex = 2;
    } else if (*(u8 *)(s + 0x2B3A) == 0) {
      pageIndex = 3;
    } else {
      pageIndex = 4;
    }
    target_02008fac(layers, 0, ((pageIndex * 0x14) + (s + 0x2D2C)));
    target_02043688(s + 0x23e8);
    target_02043aa0(s + 0x23E8, 0x18);
    if ((u32) * (u8 *)(s + 0x2B3A) <= 8U) {
      target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80189));
    } else {
      target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80188));
    }
    target_0200604c(target_020ca010, 0xE);
    target_02005f30(target_020ca010, 0x153);
    return;
  case 1:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0e98,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0eac,
                    0);
    target_020088e0(0x24, target_021f0ec0, 0, 1);
    target_020088e0(0x25, target_021f0ec0, 0, 1);
    target_020088e0(0x14, target_021f0ed8, 0, 1);
    target_020088e0(0x16, target_021f0ed8, 0, 1);
    target_020088e0(0x15, target_021f0ed8, 0, 1);
    target_01ff8540(s + 0x30EC, target_021f0ef0, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    target_02008fe0(layers + 0x64, 0, 0, s + 0x2CC8);
    target_02008fac(layers + 0x50, 0, s + 0x2CB4);
    target_02008fac(layers + 0x28, 0, s + 0x2CF0);
    target_0200604c(target_020ca010, 0x10);
    target_02005f30(target_020ca010, 0x155);
    *(u16 *)(s + 0x14F84) = (u16)((*(u16 *)(s + 0x14F84) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x150F4) = (u16)((*(u16 *)(s + 0x150F4) & ~0xC00) | 0x800);
    return;
  case 4:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0e48,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0e5c,
                    0);
    target_020088e0(0x24, target_021f0e70, 0, 1);
    target_020088e0(0x25, target_021f0e70, 0, 1);
    target_020088e0(0x14, target_021f0e84, 0, 1);
    target_020088e0(0x16, target_021f0e84, 0, 1);
    target_020088e0(0x15, target_021f0e84, 0, 1);
    *(s8 *)(layers + 0x88) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x24) = 1;
    target_0200906c(layers + 0x64, 0, 0, 0x1FU, 0xDU, s + 0x2DA4, 0,
                    target_021a2b71 * 0xD);
    target_02008fac(layers + 0x50, 0, s + 0x2D90);
    target_02008fac(layers + 0x28, 0, s + 0x2DCC);
    row = 0;
    do {
      rowHeight = (u16) * (u16 *)(s + 0x2DC4) >> 1;
      target_0200906c(layers, 0, row * rowHeight, (u32) * (u16 *)(s + 0x2DC2),
                      rowHeight, s + 0x2DB8, 0, 0);
      row += 1;
    } while (row < 6);
    target_02043688(s + 0x23e8);
    target_02043aa0(s + 0x23E8, 0x18);
    switch (target_021a2b71) {
    case 0:
      if ((u32) * (u8 *)(s + 0x2B38) <= 6U) {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80196));
      } else {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80195));
      }
      break;
    case 1:
      if ((u32) * (u8 *)(s + 0x2B39) <= 8U) {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80196));
      } else {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80195));
      }
      break;
    case 2:
      if ((u32) * (u8 *)(s + 0x2B3A) <= 8U) {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80196));
      } else {
        target_02043ae4(s + 0x23E8, target_0200c3cc(target_021a2760, 0x80195));
      }
      break;
    }
    target_0200604c(target_020ca010, 0xE);
    target_02005f30(target_020ca010, 0x153);
    return;
  case 5:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0f08,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0f1c,
                    0);
    target_020088e0(0x24, target_021f0f30, 0, 1);
    target_020088e0(0x25, target_021f0f4c, 0, 1);
    target_020088e0(0x14, target_021f0f64, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2DE0);
    target_02008fac(layers, 0, s + 0x2DF4);
    target_0200604c(target_020ca010, 0x11);
    target_02005f30(target_020ca010, 0x156);
    return;
  case 6:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0f08,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0f1c,
                    0);
    target_020088e0(0x24, target_021f0f30, 0, 1);
    target_020088e0(0x25, target_021f0f4c, 0, 1);
    target_020088e0(0x14, target_021f0f64, 0, 1);
    target_020088e0(0x16, target_021f0f7c, 0, 1);
    target_020088e0(0x17, target_021f0f7c, 0, 1);
    target_02008d08(layers + 0x28, 3U);
    target_02008d08(layers + 0x3C, 3U);
    target_02009b8c(layers);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x4C) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2E08);
    target_02008fac(layers + 0x64, 0, s + 0x2F0C);
    target_02008fac(layers, 0, s + 0x2E1C);
    target_02008fac(layers + 0x3C, 0, s + 0x2E30);
    target_02008fac(layers + 0x28, 0, s + 0x2E44);
    target_0200604c(target_020ca010, 0x11);
    target_02005f30(target_020ca010, 0x156);
    *(u16 *)(s + 0x222D4) = (u16)((*(u16 *)(s + 0x222D4) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22444) = (u16)((*(u16 *)(s + 0x22444) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x225B4) = (u16)((*(u16 *)(s + 0x225B4) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22724) = (u16)((*(u16 *)(s + 0x22724) & ~0xC00) | 0x800);
    *(u16 *)(s + 0x22A04) = (u16)((*(u16 *)(s + 0x22A04) & ~0xC00) | 0x800);
    return;
  case 7:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0f08,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0f1c,
                    0);
    target_020088e0(0x24, target_021f0f98, 0, 1);
    target_020088e0(0x14, target_021f0f64, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x10) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x2F34);
    target_02008fac(layers, 0, s + 0x2F48);
    target_0200604c(target_020ca010, 0x11);
    target_02005f30(target_020ca010, 0x156);
    return;
  case 8:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0f1c,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0f1c,
                    0);
    target_020088e0(0x24, target_021f0fb4, 0, 1);
    target_020088e0(0x25, target_021f0fd0, 0, 1);
    target_020088e0(0x14, target_021f0fb4, 0, 1);
    target_020088e0(0x16, target_021f0fd0, 0, 1);
    target_020088e0(0x15, target_021f0fb4, 0, 1);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    *(s8 *)(layers + 0x24) = 1;
    target_02008fac(layers + 0x64, 0, s + 0x2F5C);
    target_02008fac(layers + 0x28, 0, s + 0x2FE8);
    target_0200604c(target_020ca010, 0x11);
    target_02005f30(target_020ca010, 0x158);
    return;
  case 9:
    target_02007a58((0xC * target_02007eb0(0x24)) + palettes, target_021f0f08,
                    0);
    target_02007a58((0xC * target_02007eb0(0x14)) + palettes, target_021f0f1c,
                    0);
    target_02007a58((s + 0x3154), target_021ed358[target_021a2b76], 0);
    target_020088e0(0x24, target_021f0f4c, 0, 1);
    target_020088e0(0x25, target_021ed2d8[target_021a2b76], 0, 1);
    target_020088e0(0x14, target_021f0f64, 0, 1);
    target_02008d08(layers, 3U);
    target_02008d08(layers + 0x28, 3U);
    target_02009b8c(layers);
    *(s8 *)(layers + 0x60) = 1;
    *(s8 *)(layers + 0x74) = 1;
    *(s8 *)(layers + 0x10) = 1;
    *(s8 *)(layers + 0x38) = 1;
    target_02008fac(layers + 0x50, 0, s + 0x3074);
    target_0200604c(target_020ca010, 0x11);
    target_02005f30(target_020ca010, 0x15D);
    return;
  }
}