typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" {
extern int target_021a2bec, target_021a2c34, target_021a2bf0;
extern u8 target_021a0b20[], target_021a0b5c[];
int target_0202da58(u8 *);
void target_02016854(u8 *, u8 *, int, int),
    target_020169b0(u8 *, int, int, int, int, int, int),
    target_0200910c(u8 *, int, int, int, int, u8 *), target_02008e20(u8 *, int),
    target_0200f144(void *, void *, int, int), target_0200d814(u8 *),
    target_0200e560(void *, int, int), target_0200d840(u8 *, int),
    target_0200ee2c(u8 *, int);
}
extern "C" {
extern u8 target_021a2760[];
void target_021e2bc4(u8 *, void *, u8 *), target_02011960(void *, int, int),
    target_0200ea20(u8 *, int);
u8 *target_0200c3cc(u8 *, int);
}
struct State {
  u8 disabled : 1, other : 7;
};

extern "C" void ov008_021e2f18_usa_UpdateRecordSlotActions(u8 *s) {
  int empty;
  u8 *row;
  int i;
  for (i = 0; i < 2; i++) {
    row = s + 0x24c8 + i * 65536;
    if (target_0202da58(row)) {
      row[52] = 0;
      target_021e2bc4(s, &((Widget *)(s + 0x24b74))[i + 3], row + 28);
    } else
      target_021e2bc4(s, &((Widget *)(s + 0x24b74))[i + 3],
                      target_0200c3cc(target_021a2760, 0x30011));
    empty = !target_0202da58(row);
    target_02011960(&((Widget *)(s + 0x24b74))[i], 0,
                    target_021a2c34 * 6 + empty);
  }
  ((State *)(s + 0x240b8))->disabled = 0;
  u8 *record = s + 0x24c8 + target_021a2bec * 65536;
  u8 *otherRecord = s + 0x24c8 + (!target_021a2bec) * 65536;
  target_0200ea20(s + 0x2408c, 1);
  target_0200ee2c(s + 0x237ec, 1);
  target_0200ee2c(s + 0x2492c, 0);
  target_0200ee2c(s + 0x247bc, 0);
  if (target_0202da58(record)) {
    ((State *)(s + 0x23c68))->disabled = 0;
    ((State *)(s + 0x23dd8))->disabled = 1;
    ((State *)(s + 0x23f48))->disabled = 1;
    ((State *)(s + 0x24228))->disabled = 0;
    if (!target_0202da58(otherRecord))
      ((State *)(s + 0x240b8))->disabled = 1;
  } else {
    ((State *)(s + 0x23c68))->disabled = 1;
    ((State *)(s + 0x23dd8))->disabled = 0;
    ((State *)(s + 0x23f48))->disabled = 0;
    ((State *)(s + 0x24228))->disabled = 1;
  }
}
