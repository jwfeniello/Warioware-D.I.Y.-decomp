/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordLabelsAndPalettes ov028_021df664_usa_SetRecordLabelsAndPalettes
#define LoadPaletteData target_02007a08
#define GetSpriteShapeSizeIndex target_02007eb0
#define BuildTextGlyphs target_020123a0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a0a6c[];
int GetSpriteShapeSizeIndex(int);
void BuildTextGlyphs(u8 *, u8 *, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    LoadPaletteData(u8 *, int, u8 *, int, int);
}

struct Palette {
  int fields[3];
};

extern "C" void SetRecordLabelsAndPalettes(u8 *s) {
  int secondary;
  int primary;
  {
    u8 *record = *(u8 **)(s + 0x3244);
    record[52] = 0;
    BuildTextGlyphs(s + 0x2fa0, *(u8 **)(s + 0x24d0), 0, 0, 4, 0, 48, 16, 16,
                    record + 28, 1, s + 0x3258, 12, 2, 1);
    *(short *)(s + 0x2fb4) = 128;
    *(short *)(s + 0x2fb6) = 61;
  }
  {
    u8 *record = *(u8 **)(s + 0x3244);
    record[90] = 0;
    BuildTextGlyphs(s + 0x307c, *(u8 **)(s + 0x24d0), 0, 12, 4, 0, 48, 16, 16,
                    record + 72, 1, s + 0x3258, 12, 1, 1);
    *(short *)(s + 0x3090) = 248;
    *(short *)(s + 0x3092) = 147;
  }
  u8 *record = *(u8 **)(s + 0x3244);
  primary = record[168] * 32;
  secondary = record[169] * 32;
  u8 *subBank = target_021a0a6c;
  int subOffset = GetSpriteShapeSizeIndex(36);
  u8 *sub = subBank + 12 * subOffset;
  u8 *mainBank = target_021a0a6c;
  int mainOffset = GetSpriteShapeSizeIndex(20);
  u8 *main = mainBank + 12 * mainOffset;
  LoadPaletteData(sub, 96, *(u8 **)(s + 0x2518), primary, 32);
  LoadPaletteData(sub, 110, *(u8 **)(s + 0x2518), secondary + 14, 18);
  LoadPaletteData(main, 96, *(u8 **)(s + 0x2518), primary, 32);
  LoadPaletteData(main, 110, *(u8 **)(s + 0x2518), secondary + 14, 18);
}
