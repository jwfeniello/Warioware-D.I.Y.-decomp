#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"
extern "C" {
int CompareTrackPhrase(NoteEditor *, int track, int firstHalf);
}

/* SCRIPT_OP_IF_PHRASE: in the music editor, jumps to a label when one half of a
 * track has all the notes of the guide (CompareTrackPhrase), or when it has not.
 * Operands: track, [first half], [expected], label. */
extern "C" int ScriptCmdIfPhrase(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 firstHalf = 1;
  u8 expected = 0;
  u8 track = 0;
  u8 label = 0;
  ReadScriptU8(proc, &track, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &firstHalf, SCRIPT_OPERAND(command, 1));
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 2));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 3));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(NoteEditor, editor, proc, gTypeInfoCGTSEditor);
    if (editor && expected == CompareTrackPhrase(editor, track, firstHalf)) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
