/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameArchive main_0202e96c_usa_InitMicrogameArchive
#define MI_CpuCopy8 target_020956d8
#define IsCreationHeaderValid target_0202da58
#define MIi_CpuClearFast target_02095568
#define InitGameSongPatterns target_020304f0
#define ClearGameBackground target_020302c0
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"
#include "wwdiy/music.h"

#define gCreationMagic target_020b7d00
extern "C" {
extern u8 gCreationMagic[];  // "DSMIO_S"
int IsCreationHeaderValid(u8 *);
void MIi_CpuClearFast(int value, void *destination, int size), InitGameSongPatterns(u8 *),
    MI_CpuCopy8(const void *source, void *destination, int size),
    ClearGameBackground(u8 *);
}

#define HEADER ((CreationHeader *)game)
#define SONG ((MusicSong *)(game + GAME_SONG))

// Makes a new, empty microgame in `game` unless it already holds a valid
// creation (then returns 0). The header gets the versions, magic and kind
// and the author fields (MAC address, day and save id; probably those of
// this save, which ClearSaveRecordIfEnabled compares them with); the song
// gets tempo 6 (120 bpm), one pattern and two blank patterns.
extern "C" int InitMicrogameArchive(u8 *game, const u8 *authorMac, int authorDay,
                                    int authorSaveId) {
  int i;
  if (IsCreationHeaderValid(game))
    return 0;
  MIi_CpuClearFast(0, game, GAME_SIZE);
  InitGameSongPatterns(game);
  MI_CpuCopy8(gCreationMagic, HEADER->magic, 8);
  HEADER->version = CREATION_VERSION;
  HEADER->version2 = CREATION_VERSION;
  HEADER->kind = SAVE_KIND_GAME;
  SONG->tempo = MUSIC_TEMPO_DEFAULT;
  MI_CpuCopy8(authorMac, HEADER->authorMac, 6);
  HEADER->authorCreatedDay = authorDay;
  HEADER->authorSaveId = authorSaveId;
  ClearGameBackground(game);
  SONG->pattern_count = 1;
  SONG->pattern_slots = 1;
  SONG->tempo = MUSIC_TEMPO_DEFAULT;  // stored twice, as in retail
  SONG->option = 0;
  MusicSong *song = SONG;  // a local only here; earlier it compiles differently
  for (i = 0; i < GAME_SONG_PATTERNS; i++)
    song->patterns[i].extra[1] = 1;  // blank pattern
  for (int i = 0; i < GAME_PARTS; i++)
    game[GAME_PART_UNPAINTED + i] = 1;
  return 1;
}
