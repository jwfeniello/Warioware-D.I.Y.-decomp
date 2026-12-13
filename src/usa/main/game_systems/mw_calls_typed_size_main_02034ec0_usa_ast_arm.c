/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceScriptCommand main_02034ec0_usa_ast
#define CopyTutorialCommand target_02034ca8_a3
#define IsTutorialScriptDone target_02034e88
#define StopTutorialScript target_02034e08
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef int s32;

/* Copies a TutorialCommand. The call passes the new index as a third
 * argument, which CopyTutorialCommand does not use. */
s32 *  CopyTutorialCommand(TutorialCommand *, TutorialCommand *, s32);
s32 IsTutorialScriptDone(TutorialScript *);
/* Frees the file and the message bank and clears the script's state. */
void StopTutorialScript(TutorialScript *);

/* Moves the script to its next command and copies it to `current`. When
 * the script is done (IsTutorialScriptDone: the current opcode is 0 or
 * TUTORIAL_OP_END, or no commands are left) it is stopped instead
 * (StopTutorialScript). */
void AdvanceScriptCommand(TutorialScript *script)
{
  s32 index;
  if (IsTutorialScriptDone(script) != 0)
  {
    StopTutorialScript(script);
    return;
  }
  index = (script->index = script->index + 1);
  CopyTutorialCommand(&script->current, (TutorialCommand *) ((index * sizeof(TutorialCommand)) + ((u8 *) script->commands)), index);
}
