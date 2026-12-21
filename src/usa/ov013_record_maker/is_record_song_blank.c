#include "wwdiy/record_home.h"

extern int IsRecordPatternUsed();
extern SaveManagerHigh gSaveManagerHigh;

/* Whether the record's song is blank: 1 when none of its 24 patterns is
 * in use (IsRecordPatternUsed returns 0 for each), else 0.
 * The name says the opposite; see the renames file. */
int  IsRecordSongBlank()
{
  int i; 

  for ( i = 0; i < MUSIC_PATTERNS; ++i )
  {
    if ( IsRecordPatternUsed(&((RecordFile *)gSaveManagerHigh.writeRecord)->song, i) != 0 )
      return 0;
  }
  return 1;
}
