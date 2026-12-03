typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec;
extern u8 target_021cad24[], target_021a2d24[];
void target_0203029c(u8 *), target_02031fa4(u8 *), target_02032160(u8 *),
    target_0202a3dc(u8 *, int, int, int), target_0202c25c(u8 *),
    target_021e2d8c(u8 *), target_021e2f18(u8 *), target_021e3118(u8 *),
    target_021e3244(u8 *), target_02005ba4(u8 *, int);
}

extern "C" void ov008_021e27e4_usa_CommitSelectedCreationRecord(u8 *s) {
  switch (target_021a2c34) {
  case 0:
    target_0203029c(s + 0x24c8 + target_021a2bec * 65536);
    break;
  case 1:
    target_02031fa4(s + 0x24c8 + target_021a2bec * 65536);
    break;
  case 2:
    target_02032160(s + 0x24c8 + target_021a2bec * 65536);
    break;
  }
  target_0202a3dc(target_021a2d24, target_021a2c34, target_021a2bec, 0);
  target_021cad24[0xb08] = 1;
  if (target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  target_021e2d8c(s);
  target_021e2f18(s);
  target_021e3118(s);
  target_021e3244(s);
  target_02005ba4(s + 0x22654, 36);
}
