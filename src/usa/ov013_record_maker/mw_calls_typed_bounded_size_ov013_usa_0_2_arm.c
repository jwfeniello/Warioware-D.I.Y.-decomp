/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSongBlank ov013_021e2044_usa_typed_bounded
#define IsRecordPatternUsed target_021dff98
#define gSaveManagerHigh target_021cad24
/* NAMES END */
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
