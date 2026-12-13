/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeTransferScrollThumb ov005_021f6de4_usa_SizeTransferScrollThumb
#define PositionTransferScrollRows target_021f6f20
/* NAMES END */
typedef unsigned char u8;
struct Scroll {
  int mode;
  u8 pad[0x30];
  int count, total;
  u8 rest[0xa0 - 0x3c];
  int size, segments, origins[9], range;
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

extern "C" void SizeTransferScrollThumb(u8 *s) {
  State *state = target_021a2b90;
  Scroll *p = &state->list;
  int ratio =
      p->count <= 1 ? 4096 : (target_02203af0[p->mode] << 12) / p->total;
  int size = ratio * (state->list.mode == 2 ? 36 : 71) / 4096;
  int *selected = target_02204fa0[2] < size ? &size : &target_02204fa8;
  p->size = *selected;
  p->segments = p->size / 8;
  int remain = p->size;
  int start = target_021a2b90->list.mode == 2 ? 113 : 78;
  for (int i = 0; i < p->segments + 1; i++) {
    p->origins[i] = remain >= 8 ? start + i * 8 : start + remain + (i - 1) * 8;
    remain -= 8;
  }
  for (int i = p->segments + 1; i < 9; i++)
    p->origins[i] = p->origins[p->segments];
  p->range = 141 - p->origins[8];
  PositionTransferScrollRows(s);
}
