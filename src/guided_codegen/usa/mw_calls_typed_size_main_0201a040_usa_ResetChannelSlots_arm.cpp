typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_0201a9e8(u8 *);
void target_0201aef4(u8 *);
void target_0201c6ac(u8 *, unsigned, int);
void target_0201c3c8(u8 *);
void target_02018774(void *, int);
void target_0201b32c(u8 *);
}

extern "C" void main_0201a040_usa_ResetChannelSlots(u8 *s) {
  volatile unsigned irq = target_02094b6c();
  s[4] = 16;
  target_0201a9e8(s);
  target_0201aef4(s);
  for (unsigned i = 0; i < 16; ++i)
    target_0201c6ac(s, i, 1);
  *(int *)(s + 0x1630) = 0;
  target_0201c3c8(s);
  for (int i = 0; i < 16; ++i) {
    void **item = (void **)(s + i * 4 + 0x16d4);
    if (*item) {
      target_02018774(*item, 0);
      *item = 0;
    }
  }
  *(int *)(s + 0x1714) = 1;
  target_0201b32c(s);
  target_02094b80(irq);
}
