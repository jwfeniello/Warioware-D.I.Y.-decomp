/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunSequence ov013_021e1cf0_usa_RunSequence
#define gEditLock target_021a2c24
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C"{extern int gEditLock;}

/* HOME_HANDLER_LESSON_STEP: tests for a lesson (RECORD_HOME_EDIT_LESSON)
 * and does nothing either way; probably a lesson hook left empty. */
extern "C" void RunSequence(RecordHome *home){
    if (gEditLock != RECORD_HOME_EDIT_LESSON) {
        return;
    }
}
