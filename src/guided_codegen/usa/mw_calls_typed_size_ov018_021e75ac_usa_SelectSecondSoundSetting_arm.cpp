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

template <class A, class B> inline bool equalTo(const A &left, const B &right) {
  return left == right;
}

extern "C" void ov018_021e75ac_usa_SelectSecondSoundSetting(u8 *scene,
                                                            u8 *widget) {
  if (equalTo(
          target_021a2c50->patterns[target_021a2bac].second[target_021a2c48],
          widget[0xbc]))
    return;
  target_02037c78(scene, widget, 0);
  target_021a2c50->patterns[target_021a2bac].second[target_021a2c48] =
      widget[0xbc];
  target_0200f084(scene + 0x21a9c, *(short *)(widget + 20),
                  *(short *)(widget + 22), 8, 4);
  target_021ebce4(scene, target_021a2c48);
  target_02005ba4(scene + 0x2347c, 14);
}