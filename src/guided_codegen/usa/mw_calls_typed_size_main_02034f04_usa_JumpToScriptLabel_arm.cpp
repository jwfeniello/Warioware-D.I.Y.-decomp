struct Command {
  int opcode, unused, label, args[14];
};
struct Script {
  int pad;
  Command *commands;
  char reserved[0xd0];
  int count;
};
extern "C" void target_02034f8c(Script *, int);

extern "C" int main_02034f04_usa_JumpToScriptLabel(Script *script, int label,
                                                   int start) {
  int count = script->count;
  for (int i = start; i < count; i++) {
    Command cmd = script->commands[i];
    if (cmd.opcode == 36 && cmd.label == label) {
      target_02034f8c(script, i);
      return i;
    }
  }
  return -1;
}
