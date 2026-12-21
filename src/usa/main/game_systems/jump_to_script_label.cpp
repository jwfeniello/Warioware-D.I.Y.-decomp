#include "wwdiy/microgame_engine.h"
extern "C" void JumpToTutorialCommand(TutorialScript *, int);

// Looks for the first TUTORIAL_OP_LABEL command with label `label` from
// command `start` on; jumps there (JumpToTutorialCommand) and returns its
// index, or returns -1 when there is none.
extern "C" int JumpToScriptLabel(TutorialScript *script, int label,
                                 int start) {
  int count = script->count;
  for (int i = start; i < count; i++) {
    TutorialCommand command = script->commands[i];
    if (command.opcode == TUTORIAL_OP_LABEL && command.label == label) {
      JumpToTutorialCommand(script, i);
      return i;
    }
  }
  return -1;
}
