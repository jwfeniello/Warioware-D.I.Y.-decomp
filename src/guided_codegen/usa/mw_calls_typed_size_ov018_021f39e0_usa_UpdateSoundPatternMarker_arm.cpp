
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c1c;
extern int target_021a2bf4;
int target_021f7928(u8 *);
void target_0200ea20(u8 *, int);
}
extern "C" void ov018_021f39e0_usa_UpdateSoundPatternMarker(u8 *editor) {
  int mode = *(int *)(editor + 0x1c5cc);
  if (mode == 1 || mode == 5 || target_021a2c1c[2] == 24) {
    target_0200ea20(editor + 0xd734, 0);
    target_0200ea20(editor + 0xd8a4, 0);
    return;
  }
  target_0200ea20(editor + 0xd734, 1);
  target_0200ea20(editor + 0xd8a4, 0);
  int offset = *(short *)(editor + 0xda28) - 31;
  if (target_021f7928(editor)) {
    *(short *)(editor + 0xd748) =
        32 + 192 * (target_021a2c1c[2] - target_021a2bf4);
    target_0200ea20(editor + 0xd8a4, 0);
  } else {
    int scroll = *(int *)(editor + 0x1c600) / 240;
    *(short *)(editor + 0xd748) =
        offset + (target_021a2c1c[2] * 192 + 32 - ((scroll * 192) >> 12));
  }
}
