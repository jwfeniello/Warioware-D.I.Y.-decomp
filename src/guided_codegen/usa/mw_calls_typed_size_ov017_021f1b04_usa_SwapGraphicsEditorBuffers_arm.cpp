typedef unsigned char u8;
extern "C" void target_02012c1c(u8 *, u8 *);

extern "C" void ov017_021f1b04_usa_SwapGraphicsEditorBuffers(u8 *scene) {
  scene[0x1cda2] = 1;
  for (int i = 0; i < 4; ++i) {
    int index = *(int *)(scene + 0x1dd40);
    u8 *part = scene + 0x1ce40 + i * 256;
    target_02012c1c(part + (!index) * 128, part + index * 128);
    target_02012c1c(part + (*(int *)(scene + 0x1dd40)) * 128,
                    scene + 0x1d6c0 + i * 128);
  }
  *(int *)(scene + 0x1dd40) = !*(int *)(scene + 0x1dd40);
  scene[0x1cdab] = 0;
}
