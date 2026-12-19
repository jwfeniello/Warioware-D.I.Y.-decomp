/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRecordDigits_021f5654 ov005_021f5654_usa_UpdateTransferRecordDigits
#define ParseTransferRecordNumber target_021dea28
#define GetAnimationFrameIndex target_02088938
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[20];
  short x, y;
  u8 rest[368 - 24];
};
struct Digits {
  Widget item[2];
};
struct Record {
  u8 header[2], value[174];
};
extern "C" {
extern u8 *target_021a2b90;
int ParseTransferRecordNumber(u8 *), GetAnimationFrameIndex(void *);
void SetSpriteAnimationIndex(void *, short), SetControlVisibility(void *, int);
}
static inline void place(Widget *w, short x, short y) {
  w->x = x;
  w->y = y;
}

extern "C" void UpdateTransferRecordDigits_021f5654(u8 *s) {
  int row;
  int visible;
  int previous;
  int value;
  int n;
  int digit;
  Widget *w;
  int shift;
  Widget *anchor;
  Digits *digits;
  for (row = 0; row < 2; row++) {
    visible = (unsigned)row < *(unsigned *)(target_021a2b90 + 0x1738);
    if (visible)
      value = ParseTransferRecordNumber(((Record *)(target_021a2b90 + 0x1a64))[row].value);
    else
      value = 0;
    anchor = &((Widget *)(s + 0x11bcc))[row + 2];
    shift = row == *(int *)(target_021a2b90 + 0xf94);
    if (shift && !GetAnimationFrameIndex((u8 *)anchor + 0xe8))
      shift++;
    digits = &((Digits *)(s + 0x13f24))[row];
    for (n = 0; n < 2; n++) {
      previous = value;
      value /= 10;
      digit = previous - value * 10;
      w = &digits->item[n];
      place(w, shift + (anchor->x + 5 - n * 7), shift + (anchor->y + 6));
      SetSpriteAnimationIndex((u8 *)w + 0xc8, digit + 34);
      SetControlVisibility(w, visible && (digit || previous));
    }
  }
}