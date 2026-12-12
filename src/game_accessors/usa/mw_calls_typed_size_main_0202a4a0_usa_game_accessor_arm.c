/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneRecordProgress main_0202a4a0_usa_game_accessor
/* NAMES END */
#include "wwdiy/save.h"

/* Sets byte `i` of kind `kind` in SaveRecord.unknown0a8b. */
void SetSceneRecordProgress(SaveRecord *save, int kind, int i, unsigned char value) {
    save->unknown0a8b[kind][i] = value;
}
