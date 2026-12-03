typedef unsigned char u8;
extern "C" {
void target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_0200e360(u8 *), target_02037bd4(u8 *, u8 *, int, int, int);
extern int target_021a2c90;
}
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};

extern "C" void ov016_021e3358_usa_UpdateSceneSelectionWidget(u8 *scene,
                                                              int selection) {
  if (target_021a2c90 == 2)
    selection = 0;
  (*(int *)(scene + 0xc6cc)) = selection;
  if (selection >= 0 && selection < 9) {
    bool shown = ((Flags *)(scene + 0x41d8))->shown != 0;
    target_0200ea20((scene + 0x41b8), 1);
    target_0200f144((scene + 0x41b8),
                    scene + 0x34c8 + (*(int *)(scene + 0xc6cc)) * 0x170, 8, 4);
    if (!shown)
      target_0200e360((scene + 0x41b8));
    target_02037bd4(scene, (scene + 0x41b8), target_021a2c90,
                    target_021a2c90 == 0 ? (*(int *)(scene + 0xc6cc)) : 0, 0);
    target_02037bd4(scene, scene + 0x6068, target_021a2c90,
                    (*(int *)(scene + 0xc6cc)) % 8, 0);
  } else
    target_0200ea20((scene + 0x41b8), 0);
}
