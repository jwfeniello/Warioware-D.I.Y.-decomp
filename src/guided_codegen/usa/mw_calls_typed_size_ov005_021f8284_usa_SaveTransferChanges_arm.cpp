typedef unsigned char u8;
extern "C" {
extern u8 target_021a2b5f, target_021a2b65, target_021cad24[],
    target_021a2d24[];
void target_02200088(u8 *), target_0202c25c(u8 *);
int target_020263b8(), target_02026428(int);
}

extern "C" void ov005_021f8284_usa_SaveTransferChanges(u8 *s) {
  int slot = target_020263b8();
  if (target_021a2b5f || target_021a2b65 || target_02026428(slot)) {
    target_021a2b5f = 0;
    target_021a2b65 = 0;
    target_02200088(s);
    target_021cad24[0xb08] = 1;
    if (target_021cad24[0xb08])
      target_0202c25c(target_021a2d24);
  }
}
