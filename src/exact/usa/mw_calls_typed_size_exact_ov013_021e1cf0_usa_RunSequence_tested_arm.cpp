/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunSequence ov013_021e1cf0_usa_RunSequence
#define gEditLock target_021a2c24
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern u8 gEditLock[];}
extern "C" void RunSequence(u8 *editor){
    if (*(int *)gEditLock != 4) {
        return;
    }
}
