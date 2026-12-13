/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragTransferScrollThumb ov005_021f73f4_usa_DragTransferScrollThumb
#define PositionTransferScrollRows target_021f6f20
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define ClampInt_021f384c target_021f384c
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
struct Scroll {
  int mode, visible, from, to, item, offset, frame;
  u8 pad[0x34 - 28];
  int count, total;
  u8 rest[0xa0 - 0x3c];
  int size, segments, origins[9], range, x, y, origin;
  u8 idle;
};
struct State {
  u8 pad[0xf64];
  Scroll list;
};
extern "C" {
extern State *target_021a2b90;
extern signed char target_02203af0[];
extern int target_02204fa0[], target_02204fa8;
void PositionTransferScrollRows(u8 *);
}
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void ClampInt_021f384c(int *, int, int), PlaySoundEffect(void *, int),
    PlaySoundEffectAlt(void *, int);
}

extern "C" void DragTransferScrollThumb(u8 *s) {
  int old;
  int off;
  Scroll *p;
  u8 same;
  p = &target_021a2b90->list;
  old = p->visible;
  off = p->offset;
  int y = p->origin + (GetTouchPosition(gTouchInput)[1] - p->y);
  int low = p->origins[0], high = low + p->range;
  if (y < low)
    y = low;
  if (y > high)
    y = high;
  int frac = ((y - low) << 12) / p->range;
  int pos = frac * ((p->count - 1) * 40) / 4096;
  p->visible = 0;
  while (pos >= 40) {
    pos -= 40;
    p->visible++;
  }
  while (pos < 0) {
    pos += 40;
    p->visible--;
  }
  if (p->visible >= p->count - 1 || p->visible < 0)
    pos = 0;
  p->offset = pos;
  ClampInt_021f384c(&p->visible, 0, p->count - 1);
  same = 0;
  if (old == p->visible && off == p->offset)
    same = 1;
  if (p->idle && !same)
    PlaySoundEffect(s + 0x4bb88, 46);
  else if (!p->idle && same)
    PlaySoundEffectAlt(s + 0x4bb88, 1);
  p->idle = same;
  s[0x25dc] = 1;
  PositionTransferScrollRows(s);
}
