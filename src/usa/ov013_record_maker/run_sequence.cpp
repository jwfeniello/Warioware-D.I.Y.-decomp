#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_data.h"
extern "C"{}

/* HOME_HANDLER_LESSON_STEP: tests for a lesson (RECORD_HOME_EDIT_LESSON)
 * and does nothing either way; probably a lesson hook left empty. */
extern "C" void RunSequence(RecordHome *home){
    if (gEditLock != RECORD_HOME_EDIT_LESSON) {
        return;
    }
}
