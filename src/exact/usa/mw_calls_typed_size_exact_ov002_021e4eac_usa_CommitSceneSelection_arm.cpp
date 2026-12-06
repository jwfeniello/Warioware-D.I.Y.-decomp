typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d24[], target_021a5d24[], target_020c0b54;
struct G{u8 p[0x78];u8 f;};extern G target_020c975c;
extern int target_021a2c24, target_021a2c04, target_021a2c90, target_021a2ca0;
void target_0202c1a4(u8 *, u8 *), target_020022b0(void *);
}

extern "C" void ov002_021e4eac_usa_CommitSceneSelection(u8 *s) {
  target_0202c1a4(target_021a2d24, target_021a5d24);
  target_020022b0(*(void **)(s + 16));
  int mode = target_021a2c24;
  int id = target_021a2c04;
  target_021a2c90 = id;
  target_021a2ca0 = 0;
  target_020c0b54 = 0;
  if (mode == 3)
    target_020c975c.f = 1;
}