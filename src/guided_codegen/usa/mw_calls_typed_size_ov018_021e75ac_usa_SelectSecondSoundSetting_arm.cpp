/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSecondSoundSetting ov018_021e75ac_usa_SelectSecondSoundSetting
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
#define ApplyTrackInstrumentToChannel target_021ebce4
#define RefreshTrackVolumeSprite target_021eb2a8
/* NAMES END */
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
void SetWidgetTextFromTable(u8 *, u8 *, int), RefreshTrackVolumeSprite(u8 *),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int),
    ApplyTrackInstrumentToChannel(u8 *, int);
}

template <class A, class B> inline bool equalTo(const A &left, const B &right) {
  return left == right;
}

extern "C" void SelectSecondSoundSetting(u8 *scene,
                                                            u8 *widget) {
  if (equalTo(
          target_021a2c50->patterns[target_021a2bac].second[target_021a2c48],
          widget[0xbc]))
    return;
  SetWidgetTextFromTable(scene, widget, 0);
  target_021a2c50->patterns[target_021a2bac].second[target_021a2c48] =
      widget[0xbc];
  MoveWidgetToAbsolutePositionAlt(scene + 0x21a9c, *(short *)(widget + 20),
                  *(short *)(widget + 22), 8, 4);
  ApplyTrackInstrumentToChannel(scene, target_021a2c48);
  PlaySoundEffect(scene + 0x2347c, 14);
}