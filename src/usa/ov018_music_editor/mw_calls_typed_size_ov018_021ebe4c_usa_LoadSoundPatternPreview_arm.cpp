/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundPatternPreview ov018_021ebe4c_usa_LoadSoundPatternPreview
#define RefreshReferenceNoteSprites target_021eaa44
#define AllocWithFlags target_02002730
#define ClearGame target_0202e7c0
#define LoadFile target_02001304
#define ValidateLoadedCreation target_0202d79c
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* The two patterns after the song header. */
struct PatternPair {
  u8 patterns[2 * MUSIC_PATTERN_SIZE];
};
extern "C" {
u8 *AllocWithFlags(int, int);
void ClearGame(u8 *), LoadFile(int, u8 *),
    ValidateLoadedCreation(u8 *, int, int), FreeHeapLocked(u8 *),
    RefreshReferenceNoteSprites(NoteEditor *);
}

#define RECORD_BUFFER_SIZE 65536
#define RECORD_SONG_OFFSET 0xB95A /* the song inside a microgame record */

/* Loads the microgame record of file `item` into a 64 KB buffer and copies
 * the header and first two patterns of its song into referenceHeader and
 * referencePatterns, then frees the buffer and calls RefreshReferenceNoteSprites. */
extern "C" void LoadSoundPatternPreview(NoteEditor *editor, int item) {
  u8 *buffer = AllocWithFlags(RECORD_BUFFER_SIZE, 1);
  ClearGame(buffer);
  LoadFile(item, buffer);
  ValidateLoadedCreation(buffer, 0, 0);
  u8 *song = buffer + RECORD_SONG_OFFSET;
  editor->referenceHeader[0] = song[0];
  editor->referenceHeader[1] = song[1];
  editor->referenceHeader[2] = song[2];
  editor->referenceHeader[3] = song[3];
  editor->referenceHeader[4] = song[4];
  editor->referenceHeader[5] = song[5];
  editor->referenceHeader[6] = song[6];
  *(PatternPair *)editor->referencePatterns = *(PatternPair *)(song + MUSIC_SONG_PATTERNS_OFFSET);
  if (buffer)
    FreeHeapLocked(buffer);
  RefreshReferenceNoteSprites(editor);
}
