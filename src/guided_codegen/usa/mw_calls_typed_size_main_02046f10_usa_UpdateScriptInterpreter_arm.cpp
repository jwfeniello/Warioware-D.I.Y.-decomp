typedef unsigned char u8;
struct ScriptFlags {
  u8 visible : 1, input : 1, pad : 2, skipAdvance : 1, rest : 3;
};
struct ScriptState {
  u8 pad[8];
  int operation;
};
extern "C" {
extern ScriptState target_021cc990;
void target_0200fef8(u8 *), target_02034ec0(ScriptState *),
    target_0204cfe0(u8 *);
int target_02034e88(ScriptState *), target_0204700c(u8 *, int);
}

extern "C" void main_02046f10_usa_UpdateScriptInterpreter(u8 *script) {
  target_0200fef8(script);
  ScriptState *state = &target_021cc990;
  if (target_02034e88(state))
    return;
  unsigned short delayFrames = *(unsigned short *)(script + 0xda);
  if (delayFrames) {
    if (*(int *)(script + 12) < (delayFrames << 12))
      return;
    *(unsigned short *)(script + 0xda) = 0;
  }
  ScriptFlags *flags = (ScriptFlags *)(script + 0xe4);
  ((ScriptFlags *)(script + 0x21))->visible = flags->visible;
  int result;
  int *operation;
  do {
    operation = &state->operation;
    if (!operation)
      break;
    result = target_0204700c(script, *operation);
    if (flags->skipAdvance) {
      u8 bits = script[0xe4];
      bits &= ~(1u << 4);
      script[0xe4] = bits;
    } else {
      if (!script[0xd5])
        target_02034ec0(state);
      if (!result && *operation != 2 && !target_02034e88(state))
        break;
    }
  } while (!script[0xd5]);
  if (flags->input)
    target_0204cfe0(script);
}
