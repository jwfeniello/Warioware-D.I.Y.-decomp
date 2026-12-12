/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFirstSoundSetting ov018_021e73b8_usa_SelectFirstSoundSetting
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define SetWidgetTextFromTable target_02037c78
#define RefreshTrackVolumeSprite target_021eb2a8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
#define ApplyTrackInstrumentToChannel target_021ebce4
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
extern Song *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetWidgetTextFromTable(u8 *, u8 *, int), RefreshTrackVolumeSprite(u8 *),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int),
    ApplyTrackInstrumentToChannel(u8 *, int);
}

extern "C" void SelectFirstSoundSetting(u8 *scene,
                                                           u8 *widget) {
  Pattern *p = &gMusicEditSong->patterns[gMusicEditPatternIndex];
  int idx = gMusicEditTrack;
  u8 v = widget[0xbc];
  u8 *f = p->first;
  u8 old = f[idx];
  if (old == v)
    return;
  f[idx] = v;

  SetWidgetTextFromTable(scene, widget, 0);
  RefreshTrackVolumeSprite(scene);
  MoveWidgetToAbsolutePositionAlt(scene + 0x20e44, *(short *)(widget + 20),
                  *(short *)(widget + 22), 8, 4);
  PlaySoundEffect(scene + 0x2347c, 14);
}