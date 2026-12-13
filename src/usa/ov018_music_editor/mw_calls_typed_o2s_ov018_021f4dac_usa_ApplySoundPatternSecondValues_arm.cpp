/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSavedTrackPans ov018_021f4dac_usa_ApplySoundPatternSecondValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" MusicSong *volatile gMusicSong;

/* Writes the saved pans back: savedPan[i] into pan[track] of every
 * pattern of gMusicSong, probably when the pan picker is cancelled. */
extern "C" void RestoreSavedTrackPans(ArrangementScene *scene, int track) {
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    /* patterns[i].pan[track]; this byte-offset shape is needed to
     * match the retail code. */
    (track + ((u8 *)gMusicSong + i * sizeof(MusicPattern)))
        [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET] = scene->savedPan[i];
  }
}
