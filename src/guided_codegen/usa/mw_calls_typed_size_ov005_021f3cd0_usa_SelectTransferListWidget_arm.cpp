typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int target_021f2d08(u8 *);
void target_021f37a0(u8 *, int, int), target_021f43c0(u8 *, int);
}

extern "C" void ov005_021f3cd0_usa_SelectTransferListWidget(u8 *s, u8 *widget) {
  int index = -1;
  for (int i = 0; i < 8; i++) {
    if (s + 0x14694 + i * 368 == widget) {
      index = i;
      break;
    }
  }
  if (index < 0)
    return;
  target_021f43c0(s, index);
}
