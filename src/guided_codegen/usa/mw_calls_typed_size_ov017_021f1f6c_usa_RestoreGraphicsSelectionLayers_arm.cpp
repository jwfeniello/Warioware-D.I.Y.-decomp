typedef unsigned char u8;
struct Flags {
  u8 active : 1, rest : 7;
};
extern "C" {
extern u8 target_021a2760[];
extern int target_021a2c88;
u8 *target_0200c3cc(u8 *, int);
void target_02039814(u8 *, u8 *), target_02037cb4(u8 *, u8 *, int),
    target_021f3434(u8 *), target_021f1f6c(u8 *), target_021f1b04(u8 *),
    target_0201308c(u8 *, int, int), target_0200f5e0(u8 *, int),
    target_02005ba4(u8 *, int), target_02012c1c(u8 *, u8 *),
    target_020168f8(u8 *), target_021f3720(u8 *), target_021f3ae8(u8 *, int);
}

extern "C" void ov017_021f1f6c_usa_RestoreGraphicsSelectionLayers(u8 *scene) {
  if (*(int *)(scene + 0x1cd94) != 5)
    return;
  scene[0x1cd9e] = 1;
  scene[0x1cdab] = 0;
  target_02039814(scene, target_0200c3cc(target_021a2760, 0xf0066));
  for (int i = 0; i < 4; i++) {
    u8 *work = scene + 0x1ce40 + i * 256;
    target_02012c1c(work + *(int *)(scene + 0x1dd40) * 128,
                    scene + 0x1d6c0 + i * 128);
    target_02012c1c(scene + 0x1d440 + i * 128,
                    work + *(int *)(scene + 0x1dd40) * 128);
    target_020168f8(scene + 0x1ce04 + i * 12);
  }
  target_021f3720(scene);
  target_021f3ae8(scene, 0);
  ((Flags *)(scene + 23140))->active = 1;
  ((Flags *)(scene + 23512))->active = 1;
  ((Flags *)(scene + 38900))->active = 0;
  ((Flags *)(scene + 39268))->active = 0;
  ((Flags *)(scene + 39636))->active = 0;
  ((Flags *)(scene + 40004))->active = 0;
  ((Flags *)(scene + 40372))->active = 0;
  ((Flags *)(scene + 45892))->active = 1;
  *(int *)(scene + 0x1cd94) = 7;
  target_02005ba4(scene + 0x2b64, 6);
}
