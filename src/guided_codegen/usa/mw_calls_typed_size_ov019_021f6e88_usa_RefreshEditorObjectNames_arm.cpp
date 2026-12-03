typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], *target_021cb850;
u8 *target_0200c3cc(u8 *, int), *target_02031018(u8 *, int, int);
int target_0203099c(u8 *, int, int);
void target_020376c4(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_02011960(u8 *, int, int);
}
struct Widget {
  u8 pad[32], flags, rest[335];
};
struct Scene {
  u8 prefix[0x1b5f0];
  Widget items[12];
};
struct ObjectMenu {
  u8 prefix[0x185a8];
  Widget items[32];
};

extern "C" {
extern u8 target_021cad24[], target_021a2d24[];
}
struct Storage {
  u8 pad[0xb2c];
  u8 *record;
};

extern "C" void ov019_021f6e88_usa_RefreshEditorObjectNames(u8 *s) {
  for (int i = 0; i < 4; ++i) {
    u8 *name = target_0200c3cc(target_021a2760, 36);
    if (target_0203099c((*(u8 **)(target_021a2d24 + 0x28b2c)),
                        *(int *)(s + 0x2b768), i))
      name = target_02031018((*(u8 **)(target_021a2d24 + 0x28b2c)),
                             *(int *)(s + 0x2b768), i);
    target_020376c4((u8 *)&((ObjectMenu *)s)->items[i + 28], name, 14);
  }
}
