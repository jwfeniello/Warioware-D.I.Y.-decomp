/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionTransferScrollRows ov005_021f6f20_usa_PositionTransferScrollRows
/* NAMES END */
typedef unsigned char u8;
struct State {
  int mode, visible, from, to, item, offset, frame;
  u8 pad[0x34 - 28];
  int count;
  u8 rest[0xa8 - 0x38];
  int origins[9], range;
};
struct Entry {
  u8 pad[0xb0];
  short y;
  u8 end[0x170 - 0xb2];
};
extern "C" u8 *target_021a2b90;
struct Group {
  u8 pad[0x1200];
  Entry entries[9];
};
struct Block {
  u8 bytes[0x1200];
};

extern "C" void PositionTransferScrollRows(u8 *s) {
  State *p = (State *)(target_021a2b90 + 0xf64);
  for (int i = 0; i < 9; i++)
    *(short *)(s + i * 0x170 + 0x12e92) = p->origins[i];
  *(short *)(s + 0x13b82) = *(short *)(s + 0x12e92);
  *(short *)(s + 0x13cf2) = *(short *)(s + 0x13a12);
  int fraction = 0;
  if (p->count > 0)
    fraction = ((p->visible * 40 + p->offset) << 12) / ((p->count - 1) * 40);
  int delta = fraction * p->range / 4096;
  for (int i = 0; i < 9; i++)
    ((Group *)(s + i * 0x170 + 0x11be2))->entries[0].y += (short)delta;
  *(short *)(s + 0x13b82) += (short)delta;
  *(short *)(s + 0x13cf2) += (short)delta;
}
