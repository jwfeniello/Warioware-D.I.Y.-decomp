/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSongTrackInstrument ov018_021f4d20_usa_buffer_layout
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicSong *gMusicSong;

/* Sets the instrument of track `track` to `value` in every pattern of
 * gMusicSong (track 4 reaches drum_kit, which follows instrument[3]).
 * The scene is not used. */
void SetSongTrackInstrument(ArrangementScene *scene, unsigned char track, unsigned char value)
{
  int pattern;

  for (pattern = 0; pattern < (u8)gMusicSong->pattern_slots; ++pattern)
    /* gMusicSong->patterns[pattern].instrument[track], with the address built
     * in the retail order (the struct form compiles differently) */
    *(u8 *)(track + ((int)sizeof(MusicPattern) * pattern +
                     ((u32)gMusicSong + (MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_INSTRUMENT_OFFSET)))) = value;
}
