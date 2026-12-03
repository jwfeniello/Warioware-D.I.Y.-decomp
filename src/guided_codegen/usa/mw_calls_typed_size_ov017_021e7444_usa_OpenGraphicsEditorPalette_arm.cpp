typedef unsigned char u8;
struct Flag {
  u8 active : 1, rest : 7;
};
extern "C" {
extern short target_021a2b78, target_02200d3c[], target_02200a7c[];
extern unsigned target_021a2bb4;
extern int target_021a2c94;
void target_021f1dd4(u8 *), target_021f4ea4(u8 *), target_021efc38(u8 *, int),
    target_021f0180(u8 *, int), target_02011960(u8 *, int, int),
    target_0200aa2c(u8 *, int), target_021f35e0(u8 *),
    target_02005ba4(u8 *, int), target_021e7b9c(u8 *, u8 *),
    target_021f3650(u8 *), target_021f36b8(u8 *), target_0200ea20(u8 *, int);
}
extern "C" {
extern u8 target_021a2760[], target_022052c4[];
extern u8 *target_02202c6c[][5];
u8 *target_0200c3cc(u8 *, int);
void target_02039534(u8 *, u8 *), target_02011cc8(u8 *, int),
    target_021f2358(u8 *), target_0200136c(u8 *), target_01ff8364(u8 *),
    target_01ff863c(u8 *, u8 *, int, int), target_02039d3c(u8 *);
}

extern "C" void ov017_021e7444_usa_OpenGraphicsEditorPalette(u8 *scene) {
  target_021f1dd4(scene);
  target_021f4ea4(scene);
  *(int *)(scene + 0x1cd94) = 0;
  if (target_021a2c94 == 2 || target_021a2c94 == 5)
    target_02039534(
        scene,
        target_0200c3cc(target_021a2760, *(short *)(scene + 0x49ce) + 0xf0089));
  else
    target_02039534(
        scene,
        target_0200c3cc(target_021a2760, *(short *)(scene + 0x49ce) + 0xf0074));
  *(short *)(scene + 0x1de08) = 0;
  *(int *)(scene + 0x1de0c) = 0;
  *(int *)(scene + 0x1de10) = 0;
  target_02011cc8(scene + 0x7bfc, *(short *)(scene + 0x1de08));
  target_021f3650(scene);
  int active = 0;
  if (!scene[0x1cd9c]) {
    int special = target_021a2c94 == 2 || target_021a2c94 == 5;
    if (*(short *)(scene + 0x49ce) == 4 - (!special))
      active = 1;
  }
  if (active)
    target_02011960(scene + 0x9658, 0, 2);
  scene[0x9684] = (scene[0x9684] & ~1) | (active & 1);
  target_021f2358(scene);
  target_0200136c(target_022052c4);
  target_01ff8364(scene + 0x2614);
  int idx = *(short *)(scene + 0x49ce);
  int special = target_021a2c94 == 2 || target_021a2c94 == 5;
  target_01ff863c(scene + 0x2614, target_02202c6c[special][idx], 0, 1);
  target_021f0180(scene, 56);
  target_02005ba4(scene + 0x2b64, 5);
  target_02039d3c(scene);
}
