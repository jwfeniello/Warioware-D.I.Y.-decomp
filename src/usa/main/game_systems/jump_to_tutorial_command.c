#include "wwdiy/microgame_engine.h"
typedef int s32;

/* Copies a TutorialCommand. */
s32 * CopyTutorialCommand(TutorialCommand *, TutorialCommand *);

/* Makes command `index` the current one (copied to `current`); does
 * nothing when the file has no such command. */
void JumpToTutorialCommand(TutorialScript *script, s32 index) {
    if (index >= (s32) script->count) {
        return;
    }
    script->index = index;
    CopyTutorialCommand(&script->current, (TutorialCommand *) ((script->index * sizeof(TutorialCommand)) + (u8 *) script->commands));
}
