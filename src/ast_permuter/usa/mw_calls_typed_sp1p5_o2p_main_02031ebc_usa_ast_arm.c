/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBlankRecord main_02031ebc_usa_ast
#define InitBlankMusicPattern target_0202e688
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/music.h"

/* A record (a song creation, SAVE_KIND_RECORD) is 0x2000 bytes
 * (GetSaveRecordSize): the CreationHeader, then a MusicSong. */
#define RECORD_SIZE 0x2000
#define RECORD_SONG(record) ((MusicSong *)((u8 *)(record) + SAVE_HEADER_SIZE))

void InitBlankMusicPattern(MusicPattern *pattern);
void MemFill32(int value, void *destination, unsigned size);

/* Makes an empty record: clears all of it, blanks the 24 patterns and sets
 * the song header to option 0, tempo 6 (120 bpm), 24 patterns played and
 * 24 pattern slots. The header is left zero. */
void InitBlankRecord(u8 *record)
{
  int pattern;
  u8 *song;
  MemFill32(0, record, RECORD_SIZE);
  pattern = 0;
  song = record + SAVE_HEADER_SIZE;
  do
  {
    /* &RECORD_SONG(record)->patterns[pattern], computed in the retail order */
    InitBlankMusicPattern((MusicPattern *) ((pattern * MUSIC_PATTERN_SIZE) + (song + MUSIC_SONG_PATTERNS_OFFSET)));
    pattern += 1;
  }
  while (pattern < MUSIC_PATTERNS);
  RECORD_SONG(record)->option = 0;
  RECORD_SONG(record)->tempo = MUSIC_TEMPO_DEFAULT;
  RECORD_SONG(record)->pattern_count = MUSIC_PATTERNS;
  RECORD_SONG(record)->pattern_slots = MUSIC_PATTERNS;
}
