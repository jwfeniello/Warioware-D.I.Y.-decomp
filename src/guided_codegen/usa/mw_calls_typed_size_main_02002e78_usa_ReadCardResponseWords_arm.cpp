typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Dma {
  volatile unsigned source, destination, control;
};
#define CARD_CONTROL (*(volatile u32 *)0x040001a4)
#define CARD_DATA (*(volatile u32 *)0x04100010)
extern "C" int target_02002c8c(u32, u32);

extern "C" int main_02002e78_usa_ReadCardResponseWords(unsigned *out,
                                                       unsigned flags) {
  if (!target_02002c8c(0x94000000, 0))
    return 0;
  CARD_CONTROL = flags | 0xa1000000;
  for (int i = 0; i < 128; ++i) {
    while (!(CARD_CONTROL & 0x800000)) {
    }
    unsigned value = CARD_DATA;
    if (i > 5 && i < 10)
      *out++ = value;
  }
  while (CARD_CONTROL & 0x80000000u) {
  }
  return 1;
}
