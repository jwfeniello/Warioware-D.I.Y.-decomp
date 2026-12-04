typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" {
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short);
}

extern "C" void ov005_021fed60_usa_DisplayTransferEntryNumber(u8 *s, int row,
                                                              unsigned index,
                                                              int wide) {
  int offset = (wide ? 128 : 96) - 128;
  u8 *first = s + 0xa9a4 + row * 736;
  if (index + 1 < 10) {
    target_0200ea20(first, 1);
    *(short *)(s + row * 736 + 0xa9b8) = offset + 86;
    target_0200aa2c(first + 200, index + 35);
    target_0200ea20((s + 0xab14 + row * 736), 0);
  } else {
    target_0200ea20(first, 1);
    int x = offset + 84;
    *(short *)(s + row * 736 + 0xa9b8) = x;
    target_0200aa2c(first + 200, (index + 1) / 10 + 34);
    target_0200ea20((s + 0xab14 + row * 736), 1);
    *(short *)(s + row * 736 + 0xab28) = x + 4;
    target_0200aa2c((s + 0xab14 + row * 736) + 200, (index + 1) % 10 + 34);
  }
}