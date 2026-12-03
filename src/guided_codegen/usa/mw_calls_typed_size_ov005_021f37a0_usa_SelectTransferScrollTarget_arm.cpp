typedef unsigned char u8;
struct List {
  u8 pad[4];
  int current, from, to, item, offset, frame, repeat;
  u8 r[0xc34 - 0xc20];
  int count;
};
struct State {
  u8 pad[0xf64];
  List list;
};
extern "C" {
extern State *target_021a2b90;
int target_021f2d08(u8 *), target_021f37a0(u8 *, void *, int);
void target_021f384c(int *, int, int), target_02201a5c(u8 *, void *, int, int),
    target_02005ba4(void *, int), target_021f43c0(u8 *, int);
}

extern "C" int ov005_021f37a0_usa_SelectTransferScrollTarget(u8 *s, void *w,
                                                             int row) {
  List *p = &target_021a2b90->list;
  target_021f384c(&row, 0, p->count - 1);
  if (w)
    target_02201a5c(s, w, 1, 1);
  if (p->to == row)
    return 0;
  if (!w)
    target_02005ba4(s + 0x4bb88, 5);
  p->to = row;
  p->frame = 0;
  target_021f43c0(s, -1);
  return 1;
}
