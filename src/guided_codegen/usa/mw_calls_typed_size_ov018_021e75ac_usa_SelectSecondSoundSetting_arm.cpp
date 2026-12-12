/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSecondSoundSetting ov018_021e75ac_usa_SelectSecondSoundSetting
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
#define ApplyTrackVolumeToChannel target_021ebce4
#define RefreshTrackVolumeSprite target_021eb2a8
/* NAMES END */
typedef unsigned char u8;
/* MusicPattern / MusicSong (wwdiy/music.h) with unsigned bytes, as this
 * function reads them. instrument[4] is drum_kit. */
struct Pattern {
  u8 notes[256], volume[5], pan[5], instrument[5], extra[5];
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
    ApplyTrackVolumeToChannel(u8 *, int);
}

template <class A, class B> inline bool equalTo(const A &left, const B &right) {
  return left == right;
}

/* Pan picker option chosen: if the option's value (byte +0xbc of the
 * option control) differs from the edited track's pan, highlights the
 * option, stores the value, moves the marker control (editor +0x21a9c) to
 * the option's position, applies the track settings to its channel and
 * plays sound effect 14. */
extern "C" void SelectSecondSoundSetting(u8 *editor,
                                                            u8 *option) {
  if (equalTo(
          gMusicEditSong->patterns[gMusicEditPatternIndex].pan[gMusicEditTrack],
          option[0xbc]))
    return;
  SetWidgetTextFromTable(editor, option, 0);
  gMusicEditSong->patterns[gMusicEditPatternIndex].pan[gMusicEditTrack] =
      option[0xbc];
  MoveWidgetToAbsolutePositionAlt(editor + 0x21a9c, *(short *)(option + 20),
                  *(short *)(option + 22), 8, 4);
  ApplyTrackVolumeToChannel(editor, gMusicEditTrack);
  PlaySoundEffect(editor + 0x2347c, 14);
}