/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySoundPatternFirstValues ov018_021f4d60_usa_ApplySoundPatternFirstValues
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *volatile gMusicSong;

extern "C" void ApplySoundPatternFirstValues(u8 *s,
                                                                int offset) {
  for (int i = 0; i < gMusicSong[6]; ++i) {
    (offset + (gMusicSong + i * 276))[0x107] = (s + i)[0x20a18];
  }
}
