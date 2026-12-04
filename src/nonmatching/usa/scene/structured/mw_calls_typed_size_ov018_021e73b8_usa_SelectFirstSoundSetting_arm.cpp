typedef unsigned char u8;
struct Pattern {
  u8 notes[256], first[5], second[5], third[5], pad[5];
};
struct Song {
  u8 header[7];
  Pattern patterns[1];
};
extern "C" {
extern Song *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
}
extern "C" {
void target_02037c78(u8 *, u8 *, int), target_021eb2a8(u8 *),
    target_0200f084(u8 *, int, int, int, int), target_02005ba4(u8 *, int),
    target_021ebce4(u8 *, int);
}

extern "C" void ov018_021e73b8_usa_SelectFirstSoundSetting(u8 *scene,
                                                           u8 *widget) {
  if (target_021a2c50->patterns[target_021a2bac].first[target_021a2c48] ==
      widget[0xbc])
    return;
  target_021a2c50->patterns[target_021a2bac].first[target_021a2c48] =
      widget[0xbc];
  target_02037c78(scene, widget, 0);
  target_021eb2a8(scene);
  target_0200f084(scene + 0x20e44, *(short *)(widget + 20),
                  *(short *)(widget + 22), 8, 4);
  target_02005ba4(scene + 0x2347c, 14);
}