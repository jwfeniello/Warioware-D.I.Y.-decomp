struct Flags {
  unsigned char low : 3, alternate : 1, high : 4;
};
extern "C" {
extern int target_021a2bdc;
extern char target_021a0a38[], target_021a0a6c[], target_021a0ad0[],
    target_021ed24c[], target_021ed30c[], target_021ed32c[], target_021ed35c[],
    target_021f2414[], target_021f2420[], target_021f257c[], target_021f2590[],
    target_021f25a0[], target_021f25b0[], target_021f25c0[], target_021f25d4[],
    target_021f25e8[], target_021f25f8[], target_021f260c[], target_021f261c[],
    target_021f262c[], target_021f263c[], target_021f264c[], target_021f2660[],
    target_021f2678[];
void target_01ff87cc(unsigned, unsigned, unsigned);
void target_01ff87fc(unsigned, unsigned, unsigned, unsigned, unsigned);
void target_0200136c(unsigned);
void target_02007f08(unsigned, unsigned, unsigned, unsigned);
void target_02008154(unsigned);
void target_020084d0(unsigned, unsigned, unsigned);
void target_020088e0(unsigned, unsigned, unsigned, unsigned);
void target_02008e20(unsigned, unsigned);
void target_02008fac(unsigned, unsigned, unsigned);
void target_02009380(unsigned, unsigned, unsigned, unsigned);
void target_02009770(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
unsigned target_02009c9c(unsigned);
void target_02016fe4(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
void target_020176ac(unsigned, unsigned);
void target_02040bd0(unsigned);
void target_02040c04(unsigned);
}

extern "C" void ov002_021e69a8_usa_LoadMenuScreenBackgrounds(unsigned scene,
                                                             unsigned page,
                                                             int upper,
                                                             int lower) {
  unsigned title;

  target_0200136c(((unsigned)target_021f2414));
  unsigned palettes = (unsigned)target_021a0a6c;
  unsigned layers = (unsigned)target_021a0ad0;
  if (upper != 0) {
    switch (page) {

    case 0:
      target_02007f08(palettes, 0x24, ((unsigned)target_021f2420), 0);
      target_01ff87cc(scene + 0x2638, 0x24, 0);
      target_02009380(layers + 0x50, ((unsigned)target_021f2590), 0, 0);
      target_02009380(layers + 0x64, ((unsigned)target_021f25a0), 0, 0);
      target_02008e20(layers + 0x8C, 0U);
      target_02009770(layers + 0x8C, 5U, 4, 0xD001U, 0x17U, 0x11U);
      break;
    case 1:
      target_02007f08(palettes, 0x24, ((unsigned)target_021f2420), 0);
      target_01ff87cc(scene + 0x2638, 0x24, 0);
      target_02009380(layers + 0x50, ((unsigned)target_021f2590), 0, 0);
      break;
    case 2:
    case 3:
      target_02007f08(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      target_01ff87cc(((target_021a2bdc * 0x28) + (scene + 0x24F8)), 0x24, 0);
      target_01ff87cc(scene + 0x2660, 0x25, 0);
      target_02009380(
          layers + 0x50,
          *(unsigned *)(((unsigned)target_021ed35c) + (target_021a2bdc * 4)), 0,
          0);
      target_02008e20(layers + 0x64, 0U);
      break;
    case 4:
    case 5:
      target_02007f08(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      target_01ff87cc(((target_021a2bdc * 0x28) + (scene + 0x24F8)), 0x24, 0);
      target_02009380(
          layers + 0x50,
          *(unsigned *)(((unsigned)target_021ed35c) + (target_021a2bdc * 4)), 0,
          0);
      target_02040bd0(scene + 0x12854);
      target_02040c04(scene + 0x12854);
      break;
    case 6:
      target_02009380(layers + 0x50,
                      *(unsigned *)((((unsigned)target_021ed24c)) + 0x11C), 0,
                      0);
      break;
    case 7:
      target_02007f08(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      target_01ff87cc(scene + 0x24F8, 0x24, 0);
      target_020088e0(0x25, ((unsigned)target_021f25c0), 0, 1);
      target_02009380(layers + 0x50,
                      *(unsigned *)((((unsigned)target_021ed24c)) + 0x110), 0,
                      0);
      break;
    }
  }
  if (lower != 0) {
    switch (page) {

    case 0:
    case 1:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f2420), 0);
      target_01ff87cc(scene + 0x2638, 0x14, 0);
      target_02009380(layers, ((unsigned)target_021f25d4), 0, 0);
      target_02008e20(layers + 0x28, 0U);
      target_020176ac(scene + 0x22E4, 0);
      return;
    case 2:
    case 3:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f2420), 0);
      target_01ff87cc(scene + 0x2638, 0x14, 0);
      target_01ff87fc(((target_021a2bdc * 0x28) + (scene + 0x2598)), 0x17, 0, 0,
                      0x4000);
      target_01ff87fc(((target_021a2bdc * 0x28) + (scene + 0x2598)), 0x16, 0, 0,
                      0x4000);
      target_02009380(layers, ((unsigned)target_021f25d4), 0, 0);
      target_02008fac(layers + 0x3C, 0,
                      ((target_021a2bdc * 0x14) + (scene + 0x26B0)));
      target_02008fac(layers + 0x28, 0, layers + 0x3C);
      *(unsigned char *)((((target_02009c9c(0x17) * 0x14) + layers)) + 0x10) =
          1;
      *(unsigned char *)((((target_02009c9c(0x16) * 0x14) + layers)) + 0x10) =
          1;
      target_020176ac(scene + 0x22E4, 0);
      return;
    case 4:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f25e8), 0);
      target_020088e0(
          0x14,
          *(unsigned *)(((unsigned)target_021ed30c) + (target_021a2bdc * 4)), 0,
          1);
      target_020088e0(0x17, ((unsigned)target_021f25f8), 0, 1);
      target_02009380(layers + 0x3C, ((unsigned)target_021f260c), 0, 0);
      target_02009380(
          layers,
          *(unsigned *)(((unsigned)target_021ed32c) + (target_021a2bdc * 4)), 0,
          0);
      return;
    case 5:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f261c), 0);
      target_020084d0(0x17, 0, 0x8000);
      target_020088e0(0x14, *(unsigned *)((((unsigned)target_021ed24c)) + 0xCC),
                      0, 1);
      target_02009380(
          layers, *(unsigned *)((((unsigned)target_021ed24c)) + 0xEC), 0, 0);
      target_02009380(layers + 0x28, ((unsigned)target_021f262c), 0, 0);
      target_02009380(layers + 0x3C, ((unsigned)target_021f262c), 0, 0);
      target_02008e20(layers + 0x3C, 0U);
      target_02009770(layers + 0x3C, 8U, 4, 0xD001U, 0x17U, 0x11U);
      target_020176ac(scene + 0x22E4, 0);
      return;
    case 6:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f261c), 0);
      target_020088e0(0x14, *(unsigned *)((((unsigned)target_021ed24c)) + 0xCC),
                      0, 1);
      target_02009380(
          layers, *(unsigned *)((((unsigned)target_021ed24c)) + 0xEC), 0, 0);
      target_02009380(layers + 0x28, ((unsigned)target_021f260c), 0, 0);
      target_020176ac(scene + 0x22E4, 0);
      return;
    case 7:
      target_02007f08(palettes, 0x14, ((unsigned)target_021f263c), 0);
      target_020088e0(0x14, ((unsigned)target_021f264c), 0, 1);
      target_02008154(0x17);
      target_02009380(layers, ((unsigned)target_021f2660), 0, 0);
      if (((Flags *)(scene + 0x2dc53))->alternate != 0) {
        title = ((unsigned)target_021f257c);
      } else {
        title = ((unsigned)target_021f2678);
      }
      target_02009380(layers + 0x28, title, 0, 0);
      target_02008e20(layers + 0x3C, 0U);
      target_02016fe4(scene + 0x22E4, 0x17, 1, ((unsigned)target_021a0a38), 2,
                      0x15);
      break;
    }
  }
}