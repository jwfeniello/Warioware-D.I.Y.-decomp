/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTrackVolumeSprite ov018_021eb2a8_usa_RefreshTrackVolumeSprite
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 *gMusicEditSong; /* a MusicSong, read as unsigned bytes */
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetSpriteAnimationIndex(u8 *, short), SetControlVisibility(MusicWidget *, int);
}
extern "C" const short target_02208398[]; /* table of animation numbers */
/* MusicPattern with unsigned bytes. */
struct Notes {
  u8 notes[256], volume[5], tail[15];
};

/* patterns[gMusicEditPatternIndex].volume[gMusicEditTrack] */
#define EDIT_TRACK_VOLUME ((gMusicEditPatternIndex * MUSIC_PATTERN_SIZE + gMusicEditSong) + gMusicEditTrack)     [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_VOLUME_OFFSET]

/* Shows the edited track's volume index (0-4) in the volume picker:
 * volumePicker[0] shows animation target_02208398[4] + volume, and
 * volumePicker[1], visible unless the volume is 0, shows
 * target_02208398[36] + volume - 1. */
extern "C" void RefreshTrackVolumeSprite(NoteEditor *editor) {
  SetControlVisibility(&editor->volumePicker[1], EDIT_TRACK_VOLUME != 0);
  SetSpriteAnimationIndex(editor->volumePicker[0].image, target_02208398[4] + EDIT_TRACK_VOLUME);
  /* The third read goes through a volatile track index and an integer
   * address, as needed to match the retail code. */
  int track = *(volatile int *)&gMusicEditTrack;
  Notes *patterns = (Notes *)(gMusicEditSong + MUSIC_SONG_PATTERNS_OFFSET);
  int pattern = gMusicEditPatternIndex;
  long addr = (long)(patterns[pattern].volume);
  addr += track;
  int volume = *(u8 *)addr;
  if (volume)
    SetSpriteAnimationIndex(editor->volumePicker[1].image, target_02208398[36] + volume - 1);
}
