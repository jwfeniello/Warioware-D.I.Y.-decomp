/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeMenuScrollBar ov009_021e0098_usa_SizeMenuScrollBar
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetControlVisibility(u8 *, int);

extern "C" void SizeMenuScrollBar(u8 *s) {
  if ((*(int *)(s + 0x11258)) < 8) {
    SetControlVisibility(s + 0xd3f0, 0);
    return;
  }
  int left = ((7 * 4096 / (*(int *)(s + 0x11258))) * 102) / 4096 + 16;
  int count = left / 16;
  count++;
  for (int i = 0; i < count; i++) {
    if (left >= 16) {
      *(short *)(s + i * 368 + 0xd64e) = *(int *)(s + i * 4 + 0x11288) =
          33 + i * 16;
    } else {
      *(short *)(s + i * 368 + 0xd64e) = *(int *)(s + i * 4 + 0x11288) =
          33 + (i - 1) * 16 + left;
    }
    left -= 16;
  }
  for (int i = count; i < 7; i++) {
    int y = *(short *)(s + count * 368 + 0xd4de);
    *(int *)(s + i * 4 + 0x11288) = y;
    *(short *)(s + i * 368 + 0xd4de) = y;
  }
  *(short *)(s + 0xe05e) = (*(int *)(s + 0x11288)) - 8;
  *(short *)(s + 0xe1ce) = (*(int *)(s + 0x112a0)) + 8;
  (*(int *)(s + 0x11284)) = 137 - *(short *)(s + 0xe1ce);
}