/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpToScriptLabel main_02034f04_usa_JumpToScriptLabel
#define JumpToScriptRecord target_02034f8c
/* NAMES END */
struct Command {
  int opcode, unused, label, args[14];
};
struct Script {
  int pad;
  Command *commands;
  char reserved[0xd0];
  int count;
};
extern "C" void JumpToScriptRecord(Script *, int);

extern "C" int JumpToScriptLabel(Script *script, int label,
                                                   int start) {
  int count = script->count;
  for (int i = start; i < count; i++) {
    Command cmd = script->commands[i];
    if (cmd.opcode == 36 && cmd.label == label) {
      JumpToScriptRecord(script, i);
      return i;
    }
  }
  return -1;
}
