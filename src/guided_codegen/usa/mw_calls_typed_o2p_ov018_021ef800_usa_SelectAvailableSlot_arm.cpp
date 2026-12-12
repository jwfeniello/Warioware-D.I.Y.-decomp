/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAvailableSlot ov018_021ef800_usa_SelectAvailableSlot
#define gMusicSong target_021a2c1c
#define InitTempoTiming target_020346e8
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define SelectSoundPattern target_021f6550
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ApplyTrackVolumeToChannel target_021ebce4
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern u8 *gMusicEditSong, target_0220ad1c[];
extern MusicSong *gMusicSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
void SetWidgetTextFromTable(u8 *, u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int), ApplyTrackVolumeToChannel(u8 *, int),
    PlaySoundEffect(u8 *, int), SetSoundEditorMode(u8 *, int),
    SelectArrangementSlot(u8 *, int, int), SelectSoundPattern(u8 *, int),
    InitTempoTiming(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int);
int IsSoundPatternInactive_021ed3c8(MusicSong *, int);
}
/* Switches the editor to mode 2 and selects the first arrangement slot whose
 * pattern IsSoundPatternInactive_021ed3c8 does not report (selecting its
 * pattern; InitTempoTiming gets slot * 32, probably its first step), then clears
 * flag 0x80 of editor byte 0x58. */
extern "C" void SelectAvailableSlot(u8 *editor) {
  SetSoundEditorMode(editor, 2);
  /* gMusicSong is re-read through a volatile access to match. */
  for (int i = 0; i < (u8)(*(MusicSong *volatile *)&gMusicSong)->pattern_slots; i++) {
    if (!IsSoundPatternInactive_021ed3c8(gMusicSong, i)) {
      SelectArrangementSlot(editor, i, 0);
      SelectSoundPattern(editor, i);
      InitTempoTiming(editor + 0x1c5e4, i * MUSIC_STEPS);
      break;
    }
  }
  editor[0x58] &= ~0x80;
}
