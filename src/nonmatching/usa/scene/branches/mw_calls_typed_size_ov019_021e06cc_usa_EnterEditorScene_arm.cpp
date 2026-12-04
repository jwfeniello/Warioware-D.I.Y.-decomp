typedef unsigned char u8;
extern "C" {
extern u8 target_021a2b70, target_021b5d24[], target_021cad24[];
extern int target_021a2c24;
void target_021e078c(u8 *);
}

extern "C" void ov019_021e06cc_usa_EnterEditorScene(u8 *s) {
  if (target_021a2b70) {
    *(u8 **)(target_021cad24 + 0xb2c) = target_021b5d24;
    target_021a2c24 = 4;
  }
  target_021e078c(s);
}