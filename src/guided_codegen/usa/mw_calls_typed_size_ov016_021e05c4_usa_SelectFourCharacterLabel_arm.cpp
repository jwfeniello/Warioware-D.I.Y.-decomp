typedef unsigned char u8;
extern "C" {
extern int target_021a2c24;
extern const char *target_021e419c;
extern u8 target_021a2760[];
void target_0200c2e0(u8 *, int), target_0200c390(u8 *, int);
const char *target_0200c3cc(u8 *, int);
}

extern "C" void ov016_021e05c4_usa_SelectFourCharacterLabel(u8 *, char *out,
                                                            const u8 *name) {
  if (target_021a2c24 == 2 || target_021a2c24 == 3) {
    if (out) {
      int i = 0;
      const char *text = target_021e419c;
      for (; i < 4; i++)
        *out++ = text[i];
    }
    return;
  }
  target_0200c2e0(target_021a2760, 32);
  int sum = 0;
  if (name) {
    for (int i = 0; i < 19; i++)
      sum += *name++;
    sum %= 100;
  }
  const char *text = target_0200c3cc(target_021a2760, 0x200000 + sum);
  if (out)
    for (int i = 0; i < 4; i++)
      *out++ = text[i];
  target_0200c390(target_021a2760, 32);
}
