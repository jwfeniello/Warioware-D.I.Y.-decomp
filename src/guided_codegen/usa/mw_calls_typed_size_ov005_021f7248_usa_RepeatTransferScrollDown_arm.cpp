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

extern "C" void ov005_021f7248_usa_RepeatTransferScrollDown(u8 *s) {
  List *p = &target_021a2b90->list;
  if (--p->repeat < 0 && !target_021f2d08(s)) {
    target_021f37a0(s, 0, p->current + 1);
    target_021a2b90->list.repeat = 8;
  }
}
