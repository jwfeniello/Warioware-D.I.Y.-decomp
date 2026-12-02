typedef unsigned char u8;
extern "C" {
void target_0201b554(u8 *, u8 *);
void target_020186dc(u8 *), target_02018744(u8 *, int);
}

extern "C" void main_0201b32c_usa_InitChannelRecords(u8 *s) {
  for (int i = 0; i < 64; ++i) {
    target_0201b554(s, s + 0x1ac + i * 24);
    ((int *)(s + 0x7ac))[i] = 0;
  }
  *(int *)(s + 0x8ac) = 0;
  *(int *)(s + 0x8b0) = 1;
  target_020186dc(s + 0x8f4);
  target_02018744(s + 0x8f4, 0);
  *(int *)(s + 0x91c) = 13;
  target_02018744(s + 0x8f4, 0);
  *(int *)(s + 0x920) = 0;
  target_02018744(s + 0x8f4, 0);
  *(int *)(s + 0x924) = 1;
  target_02018744(s + 0x8f4, 0);
  *(int *)(s + 0x928) = 255;
  *(u8 **)(s + 0x938) = s;
  target_020186dc(s + 0x944);
  target_02018744(s + 0x944, 0);
  *(int *)(s + 0x96c) = 14;
  target_02018744(s + 0x944, 0);
  *(int *)(s + 0x970) = 0;
  target_02018744(s + 0x944, 0);
  *(int *)(s + 0x974) = 1;
  target_02018744(s + 0x944, 0);
  *(int *)(s + 0x978) = 255;
  *(u8 **)(s + 0x988) = s;
  for (unsigned i = 0; i < 16; ++i) {
    target_020186dc(s + 0x994 + i * 92);
    target_02018744(s + 0x994 + i * 92, 0);
    *(int *)(s + i * 92 + 0x9bc) = 13;
    target_02018744(s + 0x994 + i * 92, 0);
    *(int *)(s + i * 92 + 0x9c0) = i;
    *(u8 **)(s + i * 92 + 0x9cc) = s;
    target_020186dc(s + 0xf54 + i * 92);
    target_02018744(s + 0xf54 + i * 92, 0);
    *(int *)(s + i * 92 + 0xf7c) = 14;
    target_02018744(s + 0xf54 + i * 92, 0);
    *(int *)(s + i * 92 + 0xf80) = i;
    *(u8 **)(s + i * 92 + 0xf8c) = s;
  }
  *(u8 *)(s + 0x1514) = 0;
  *(u8 *)(s + 0x1515) = 0;
  *(u8 *)(s + 0x1516) = 0;
  *(unsigned short *)(s + 0x1518) = 0;
  *(u8 *)(s + 0x151a) = 0;
  *(u8 *)(s + 0x151c) = 0;
}
