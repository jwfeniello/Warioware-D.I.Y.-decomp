/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionBoardScrollBar ov009_021e01c4_usa_PositionMenuScrollBar
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetControlVisibility(u8 *, int);

struct SpritePosition {
  u8 pad[0x70];
  short y;
};

struct ViewRow {
  u8 pad[0x11288];
  int y;
};

/* Every frame: draws the scroll bar's thumb from seven pieces and two end
 * pieces, hiding pieces that fall on the same place, and moves them down by
 * the part of the list scrolled so far. */
extern "C" void PositionBoardScrollBar(u8 *s) {
  for (int i = 0; i < 7; i++) {
    *(short *)(s + i * 368 + 0xd64e) = ((ViewRow *)(s + i * 4))->y;
    if (i > 0 &&
        *(int *)(s + i * 4 + 0x11288) == ((int *)(s + i * 4 + 0x11288))[-1]) {
      SetControlVisibility(s + 0xd4c8 + (i + 1) * 368, 0);
    }
  }
  *(short *)(s + 0xe05e) = (*(int *)(s + 0x11288)) - 8;
  *(short *)(s + 0xe1ce) = (*(int *)(s + 0x112a0)) + 8;
  int fraction =
      ((*(int *)(s + 0x11264)) * 4096) / (((*(int *)(s + 0x11258)) - 7) * 19);
  short delta = fraction * (*(int *)(s + 0x11284)) / 4096;
  if (delta < 0)
    delta = 0;
  for (int i = 0; i < 7; i++)
    ((SpritePosition *)(s + i * 368 + 0xd5de))->y += delta;
  *(short *)(s + 0xe05e) += delta;
  *(short *)(s + 0xe1ce) += delta;
}