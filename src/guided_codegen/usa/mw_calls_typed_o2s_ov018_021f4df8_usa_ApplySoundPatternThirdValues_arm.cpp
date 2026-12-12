/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternThirdValues ov018_021f4df8_usa_ApplySoundPatternThirdValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *volatile gMusicSong;

extern "C" void ApplySoundPatternThirdValues(u8 *s,
                                                                int offset) {
  for (int i = 0; i < gMusicSong[6]; ++i) {
    (offset + (gMusicSong + i * 276))[0x111] = (s + i)[0x20a00];
  }
}
