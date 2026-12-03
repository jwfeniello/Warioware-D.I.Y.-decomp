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

extern "C" void ov017_021e78b4_usa_SelectGraphicsEditorTool(u8 *scene) {
  target_021f1dd4(scene);
  target_021f4ea4(scene);
  *(int *)(scene + 0x1cd94) = 0;
  target_021a2b78 = *(short *)(scene + 0x6622);
  target_021a2bb4 = *(unsigned *)(scene + 0x1ddf4);
  target_021efc38(scene, 24);
  int margin = (target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2;
  if (*(unsigned *)(scene + 0x1ddf4) <
      (*(unsigned *)(scene + 0x2534) >> 1) - margin) {
    scene[0x9684] &= ~1;
  } else {
    target_02011960(scene + 0x9658, 0, 0);
    target_0200aa2c(scene + 0x9720, 95);
    ((Flag *)(scene + 0x9684))->active = !scene[0x1cd9c];
  }
  target_021f35e0(scene);
  target_02005ba4(scene + 0x2b64, target_02200d3c[target_021a2b78 * 32]);
  target_021e7b9c(scene, scene + 0x6634 + *(short *)(scene + 0x6622) * 372);
}
