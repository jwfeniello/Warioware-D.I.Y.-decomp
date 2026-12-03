typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d5f[];
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, short),
    target_021fc840(u8 *, const char *);
}

extern "C" void ov005_02201dd8_usa_DisplayTransferName(u8 *s, int useName) {
  const char *name = 0;
  if (*(int *)(s + 0x25e4) != 2) {
    target_0200ea20(s + 0x45b4, 1);
    target_0200aa2c(s + 0x467c, useName ? 121 : 122);
    name =
        useName ? (const char *)target_021a2d5f : *(const char **)(s + 0x39fb0);
  }
  target_021fc840(s, name);
}
