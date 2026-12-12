/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternThirdValues ov018_021f4df8_usa_ApplySoundPatternThirdValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" MusicSong *volatile gMusicSong;

/* Copies one byte per pattern from the editor (+0x20a00 + pattern) into the
 * instrument of `track` in every pattern slot of gMusicSong. */
extern "C" void ApplySoundPatternThirdValues(u8 *editor,
                                                                int track) {
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    /* patterns[i].instrument[track]; this byte-offset shape is needed to
     * match the retail code. */
    (track + ((u8 *)gMusicSong + i * sizeof(MusicPattern)))
        [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_INSTRUMENT_OFFSET] = (editor + i)[0x20a00];
  }
}
