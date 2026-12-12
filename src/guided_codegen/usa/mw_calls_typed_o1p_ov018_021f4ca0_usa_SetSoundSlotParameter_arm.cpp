/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundSlotParameter ov018_021f4ca0_usa_SetSoundSlotParameter
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" MusicSong *gMusicSong;

/* Sets the volume index of track `track` to `value` in every pattern of gMusicSong. */
extern "C" void SetSoundSlotParameter(void *editor, u8 track, u8 value) {
  for (int pattern = 0; pattern < (u8)gMusicSong->pattern_slots; ++pattern) {
    /* gMusicSong->patterns[pattern].volume[track], with the address built in
     * the retail order, with a signed pattern offset (the struct form and an
     * unsigned sizeof compile differently) */
    *(u8 *)(track + (pattern * (int)sizeof(MusicPattern) +
                     ((unsigned)gMusicSong + 0x107))) = value;
  }
}
