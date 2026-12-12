/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSongTrackVolume ov018_021f4ca0_usa_SetSoundSlotParameter
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" MusicSong *gMusicSong;

/* Sets the volume index of track `track` to `value` in every pattern of
 * gMusicSong (the volume picker, SelectSoundSlotPromptOption). The scene
 * is not used. */
extern "C" void SetSongTrackVolume(ArrangementScene *scene, u8 track, u8 value) {
  for (int pattern = 0; pattern < (u8)gMusicSong->pattern_slots; ++pattern) {
    /* gMusicSong->patterns[pattern].volume[track], with the address built in
     * the retail order, with a signed pattern offset (the struct form and an
     * unsigned sizeof compile differently) */
    *(u8 *)(track + (pattern * (int)sizeof(MusicPattern) +
                     ((unsigned)gMusicSong + (MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_VOLUME_OFFSET)))) = value;
  }
}
