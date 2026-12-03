typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021a2d24[];
extern int target_021a2cc4;
void target_02028600(u8 *, int), target_0202c25c(u8 *),
    target_021eafa8(u8 *, int), target_0200ee2c(u8 *, int),
    target_02005ba4(u8 *, int);
}

extern "C" void ov002_021e4668_usa_SaveCurrentSelection(u8 *s) {
  target_02028600(target_021a2d24, target_021a2cc4);
  target_021cad24[0xb08] = 1;
  if (target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  target_021eafa8(s, 1);
  target_0200ee2c(s + 0x10c2c, 0);
  target_02005ba4(s + 0x120, 36);
}
