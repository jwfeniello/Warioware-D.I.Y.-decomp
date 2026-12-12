/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundSlotParameter ov018_021f4ca0_usa_SetSoundSlotParameter
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *gMusicSong;
extern "C" void SetSoundSlotParameter(void *, u8 slot,
                                                         u8 value) {
  for (int row = 0; row < gMusicSong[6]; ++row) {
    *(u8 *)(slot + (row * 0x114 + ((unsigned)gMusicSong + 0x107))) = value;
  }
}
