/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFirstSoundSetting ov018_021e73b8_usa_SelectFirstSoundSetting
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define SetWidgetTextFromTable target_02037c78
#define RefreshTrackVolumeSprite target_021eb2a8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
#define ApplyTrackVolumeToChannel target_021ebce4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetWidgetTextFromTable(u8 *, u8 *, int), RefreshTrackVolumeSprite(u8 *),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int),
    ApplyTrackVolumeToChannel(u8 *, int);
}

/* Sets the volume index of the edited track in the edited pattern to the
 * pressed button's value (byte 0xBC). If it changed, updates the label and the
 * volume sprite, moves the cursor widget (0x20E44) onto the button and plays
 * sound effect 14. */
extern "C" void SelectFirstSoundSetting(u8 *editor, u8 *button) {
  MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
  int track = gMusicEditTrack;
  u8 value = button[0xbc];
  /* Read through a u8 pointer, as the retail code does. */
  u8 *volume = (u8 *)pattern->volume;
  u8 old = volume[track];
  if (old == value)
    return;
  volume[track] = value;

  SetWidgetTextFromTable(editor, button, 0);
  RefreshTrackVolumeSprite(editor);
  MoveWidgetToAbsolutePositionAlt(editor + 0x20e44, *(short *)(button + 0x14),
                                  *(short *)(button + 0x16), 8, 4);
  PlaySoundEffect(editor + 0x2347c, 14);
}
