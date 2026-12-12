/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayTransferEntryNumber ov005_021fed60_usa_DisplayTransferEntryNumber
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" {
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void DisplayTransferEntryNumber(u8 *s, int row,
                                                              unsigned index,
                                                              int wide) {
  int offset = (wide ? 128 : 96) - 128;
  u8 *first = s + 0xa9a4 + row * 736;
  if (index + 1 < 10) {
    SetControlVisibility(first, 1);
    *(short *)(s + row * 736 + 0xa9b8) = offset + 86;
    SetSpriteAnimationIndex(first + 200, index + 35);
    SetControlVisibility((s + 0xab14 + row * 736), 0);
  } else {
    SetControlVisibility(first, 1);
    int x = offset + 84;
    *(short *)(s + row * 736 + 0xa9b8) = x;
    SetSpriteAnimationIndex(first + 200, (index + 1) / 10 + 34);
    SetControlVisibility((s + 0xab14 + row * 736), 1);
    *(short *)(s + row * 736 + 0xab28) = x + 4;
    SetSpriteAnimationIndex((s + 0xab14 + row * 736) + 200, (index + 1) % 10 + 34);
  }
}