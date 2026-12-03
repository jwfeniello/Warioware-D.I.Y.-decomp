typedef unsigned char u8;
extern "C" {
extern u8 target_021a0a6c[];
int target_02007eb0(int);
void target_020123a0(u8 *, u8 *, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    target_02007a08(u8 *, int, u8 *, int, int);
}

struct Palette {
  int fields[3];
};

extern "C" void ov028_021df664_usa_SetRecordLabelsAndPalettes(u8 *s) {
  int secondary;
  int primary;
  {
    u8 *record = *(u8 **)(s + 0x3244);
    record[52] = 0;
    target_020123a0(s + 0x2fa0, *(u8 **)(s + 0x24d0), 0, 0, 4, 0, 48, 16, 16,
                    record + 28, 1, s + 0x3258, 12, 2, 1);
    *(short *)(s + 0x2fb4) = 128;
    *(short *)(s + 0x2fb6) = 61;
  }
  {
    u8 *record = *(u8 **)(s + 0x3244);
    record[90] = 0;
    target_020123a0(s + 0x307c, *(u8 **)(s + 0x24d0), 0, 12, 4, 0, 48, 16, 16,
                    record + 72, 1, s + 0x3258, 12, 1, 1);
    *(short *)(s + 0x3090) = 248;
    *(short *)(s + 0x3092) = 147;
  }
  u8 *record = *(u8 **)(s + 0x3244);
  primary = record[168] * 32;
  secondary = record[169] * 32;
  u8 *subBank = target_021a0a6c;
  int subOffset = target_02007eb0(36);
  u8 *sub = subBank + 12 * subOffset;
  u8 *mainBank = target_021a0a6c;
  int mainOffset = target_02007eb0(20);
  u8 *main = mainBank + 12 * mainOffset;
  target_02007a08(sub, 96, *(u8 **)(s + 0x2518), primary, 32);
  target_02007a08(sub, 110, *(u8 **)(s + 0x2518), secondary + 14, 18);
  target_02007a08(main, 96, *(u8 **)(s + 0x2518), primary, 32);
  target_02007a08(main, 110, *(u8 **)(s + 0x2518), secondary + 14, 18);
}
