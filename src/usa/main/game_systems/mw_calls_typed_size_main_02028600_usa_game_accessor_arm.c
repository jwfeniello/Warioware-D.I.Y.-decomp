/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearBlenderStageScores main_02028600_usa_game_accessor
/* NAMES END */
#include "wwdiy/save.h"

/* Clears the three scores of one ov002 menu entry. */
void ClearBlenderStageScores(SaveRecord *save, int entry) {
    int i;
    for (i = 0; i < BLENDER_STAGE_SCORES; ++i) {
        save->stageScores[entry][i] = 0;
    }
}
