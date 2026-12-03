typedef unsigned char u8;
extern "C" {
u8 *target_0201168c(u8 *, int);
void target_02037cb4(u8 *, u8 *, int), target_02012c1c(u8 *, u8 *),
    target_02013a84(u8 *, int, int, int, int, int), target_020168f8(u8 *),
    target_02005ba4(u8 *, int), target_02039d3c(u8 *);
int target_021f5de8(u8 *);
}

extern "C" void ov017_021e76b4_usa_CommitGraphicsEditorLayer(u8 *scene) {
  target_02037cb4(
      scene, target_0201168c(scene + 0x5950, *(short *)(scene + 0x5a26)), 0);
  if (*(int *)(scene + 0x1cd94) == 5) {
    scene[0x1cd9e] = 1;
    for (int i = 0; i < 4; i++)
      target_02012c1c(scene + 0x1ce40 + i * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      scene + 0x1d6c0 + i * 128);
    if (*(short *)(scene + 0x5a26) == 1)
      target_02013a84(scene + 0x1ce40 + *(int *)(scene + 0x1ddb0) * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      *(int *)(scene + 0x1ddb4), *(int *)(scene + 0x1ddb8),
                      *(int *)(scene + 0x1ddbc), *(int *)(scene + 0x1ddc0),
                      target_021f5de8(scene));
    int i = *(int *)(scene + 0x1ddb0);
    target_02012c1c(scene + 0x1d440 + i * 128,
                    scene + 0x1ce40 + i * 256 +
                        *(int *)(scene + 0x1dd40) * 128);
    target_020168f8(scene + 0x1ce04 + *(int *)(scene + 0x1ddb0) * 12);
  }
  target_02005ba4(scene + 0x2b64, 5);
  target_02039d3c(scene);
}
