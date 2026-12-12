/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPatternColumnValue ov018_021f4d20_usa_buffer_layout
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gMusicSong[];

void  SetSoundPatternColumnValue(void *a1, unsigned char a2, unsigned char a3)
{
  int i; 

  for ( i = 0; i < *(unsigned char *)((*(u32 *)gMusicSong) + 6); ++i )
    *(u8 *)(a2 + (276 * i + ((*(u32 *)gMusicSong) + 273))) = a3;
}
