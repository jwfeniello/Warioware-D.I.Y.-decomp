/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameArchive main_0202e96c_usa_InitMicrogameArchive
#define MemCopyAsm target_020956d8
#define IsValidArchiveHeader target_0202da58
#define MemFill32 target_02095568
#define InitBothTrackEntries target_020304f0
#define ClearMicrogameScriptData target_020302c0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020b7d00[];
int IsValidArchiveHeader(u8 *);
void MemFill32(int, void *, int), InitBothTrackEntries(u8 *),
    MemCopyAsm(const void *, void *, int), ClearMicrogameScriptData(u8 *);
}
struct Track {
  u8 bytes[0x114];
};
struct Music {
  u8 header[7];
  Track tracks[2];
};
struct Game {
  u8 prefix[0xb95a];
  Music music;
};

extern "C" int InitMicrogameArchive(u8 *game,
                                                      const u8 *author, int id,
                                                      int date) {
  int i;
  if (IsValidArchiveHeader(game))
    return 0;
  MemFill32(0, game, 0x10000);
  InitBothTrackEntries(game);
  MemCopyAsm(target_020b7d00, game + 8, 8);
  *(u16 *)game = 17;
  *(u16 *)(game + 2) = 17;
  game[0xa4] = 0;
  game[0xb95b] = 6;
  MemCopyAsm(author, game + 0xda, 6);
  *(u16 *)(game + 0xe0) = id;
  *(int *)(game + 0xe4) = date;
  ClearMicrogameScriptData(game);
  game[0xb95c] = 1;
  game[0xb960] = 1;
  game[0xb95b] = 6;
  game[0xb95a] = 0;
  Music *music = &((Game *)game)->music;
  for (i = 0; i < 2; i++)
    music->tracks[i].bytes[0x110] = 1;
  for (int i = 0; i < 5; i++)
    game[0xf680 + i] = 1;
  return 1;
}
