/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGeneratedPatternToSongRecords ov018_021fa2ac_usa_recovered_types
#define MemCopyAsm target_020956d8_a3
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

/* The song generator's state (see ComposeGeneratedSong). */
struct Composer {
    u8 padding_0[0x350f];
    u8 pattern_count_x4;    /* 0x350f number of patterns * 4 */
    u8 padding_3510[9];
    s8 preset;              /* 0x3519 preset chosen for style 5 */
    u8 padding_351a[114];
    /* 0x358c Rhythm presets, 0x84 bytes each: drum kit, rhythm volume,
     * 2 unused bytes, then the MUSIC_DRUM_ROWS * MUSIC_STEPS drum hits. */
    u8 *rhythm_presets;
};
extern void MemCopyAsm(const void *source, void *destination, u32 size);

/* Copies the chosen rhythm preset (drum kit, rhythm volume and drum hits)
 * into each of the generated patterns. */
void CopyGeneratedPatternToSongRecords(struct Composer *composer, MusicPattern *patterns)
{
  int i;
  MusicPattern *pattern;

  /* The unsigned shift matches retail. */
  for (i = 0; i < (int)((u32)composer->pattern_count_x4 >> 2); i++) {
    pattern = &patterns[i];
    pattern->volume[4] = composer->rhythm_presets[composer->preset * 0x84 + 1];
    pattern->drum_kit = composer->rhythm_presets[composer->preset * 0x84];
    MemCopyAsm(composer->rhythm_presets + composer->preset * 0x84 + 4, pattern->drums, sizeof(pattern->drums));
  }
}
