typedef unsigned char u8;
struct Pair {
  int v[2];
};
struct Flags {
  u8 spare : 7, hidden : 1;
};
extern "C" {
extern Pair target_020bfc00;
void target_0200ea20(u8 *, int);
void target_0200ee5c(u8 *, int, Pair);
}

extern "C" void ov002_021e9ab0_usa_ResetWidgetPosition(void *, u8 *widget,
                                                       int active,
                                                       Pair position) {
  if (active)
    target_0200ea20(widget, 1);
  ((Flags *)(widget + 32))->hidden = !active;
  *(Pair *)(widget + 172) = target_020bfc00;
  *(Pair *)(widget + 180) = target_020bfc00;
  target_0200ee5c(widget, active, position);
}
