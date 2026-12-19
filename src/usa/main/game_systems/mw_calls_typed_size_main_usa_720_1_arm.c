/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWorkRecord main_02032028_usa_typed
/* NAMES END */
#include "wwdiy/music.h"
#include "wwdiy/save.h"

/* A saved record: the header and the song. */
typedef struct SavedRecord {
    CreationHeader header;
    MusicSong song;
} SavedRecord;

/* Clears the "blank" mark (see MarkRecordPatternEdited) of every pattern that a
 * shipped record plays. */
void ResetWorkRecord(SavedRecord *record)
{
    int i;

    for (i = 0; i < (u8)record->song.pattern_count; ++i) {
        record->song.patterns[i].extra[1] = 0;
    }
}
