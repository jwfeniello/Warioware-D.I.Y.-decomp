/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternSecondValues ov018_021f4dac_usa_ApplySoundPatternSecondValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *volatile gMusicSong;

extern "C" void ApplySoundPatternSecondValues(u8 *s,
                                                                 int offset) {
  for (int i = 0; i < gMusicSong[6]; ++i) {
    (offset + (gMusicSong + i * 276))[0x10c] = (s + i)[0x20a30];
  }
}
