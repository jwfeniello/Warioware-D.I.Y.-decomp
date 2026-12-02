typedef unsigned char u8;
extern "C" void target_0201ce00(u8 *, u8 *, int);

extern "C" void main_0201ce94_usa_DispatchChannelEntry(u8 *s, int a, int b,
                                                       int data,
                                                       unsigned type) {
  if (type == 13 || (unsigned)type == 14) {
    if (*(int *)(s + a * 0x5c + 0x9c4) != b)
      return;
    target_0201ce00(s, s + 0x994 + a * 0x5c, data);
    return;
  }
  for (unsigned i = 0; i < 16; ++i) {
    u8 *entry = *(u8 **)(s + i * 4 + 0x16d4);
    if (entry && a == *(int *)(entry + 0x2c) && b == *(int *)(entry + 0x30)) {
      target_0201ce00(s, entry, data);
      return;
    }
  }
}
