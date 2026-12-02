typedef unsigned char u8;
extern "C" {
int *target_0201eb90(u8 *);
unsigned target_0201d3ec(void *), target_0201d454(void *);
int target_0201f358(unsigned, unsigned, unsigned);
}

extern "C" void main_0201d820_usa_SelectChannelTransferSize(u8 *s) {
  unsigned best;
  unsigned mode;
  unsigned a;
  unsigned b;
  unsigned n;
  mode = s[0x24];
  best = 0;
  for (n = 2; n <= 512; n += 2) {
    target_0201eb90(s)[3] = n;
    target_0201eb90(s)[4] = n;
    a = (unsigned short)target_0201d3ec(*(void **)(s + 0x1750));
    b = (unsigned short)target_0201d454(*(void **)(s + 0x1750));
    if (!target_0201f358(a, b, mode) || a > 508 || b > 510)
      break;
    best = n;
  }
  target_0201eb90(s)[3] = best;
  target_0201eb90(s)[4] = best;
}
