/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneRecordProgress main_0202a4a0_usa_game_accessor
/* NAMES END */
#include "wwdiy/save.h"

/* Sets byte `i` of kind `kind` in SaveRecord.lessonStepsDone. */
void SetSceneRecordProgress(SaveRecord *save, int kind, int i, unsigned char value) {
    save->lessonStepsDone[kind][i] = value;
}
