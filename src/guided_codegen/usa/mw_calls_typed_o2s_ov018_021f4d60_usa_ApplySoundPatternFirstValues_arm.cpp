/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSavedTrackVolumes ov018_021f4d60_usa_ApplySoundPatternFirstValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" MusicSong *volatile gMusicSong;

/* Writes the saved volumes back: savedVolume[i] into volume[track] of
 * every pattern of gMusicSong, probably when the volume picker is
 * cancelled. */
extern "C" void RestoreSavedTrackVolumes(ArrangementScene *scene, int track) {
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    /* patterns[i].volume[track]; this byte-offset shape is needed to
     * match the retail code. */
    (track + ((u8 *)gMusicSong + i * sizeof(MusicPattern)))
        [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_VOLUME_OFFSET] = scene->savedVolume[i];
  }
}
