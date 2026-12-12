/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptInterpreter main_02046f10_usa_UpdateScriptInterpreter
#define IsTutorialScriptDone target_02034e88
#define UpdateChildWidgetsWithTime target_0200fef8
#define AdvanceScriptCommand target_02034ec0
#define UpdateScriptTouchInputAnimation target_0204cfe0
#define ExecuteScriptCommand target_0204700c
/* NAMES END */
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
void UpdateChildWidgetsWithTime(u8 *), AdvanceScriptCommand(ScriptState *),
    UpdateScriptTouchInputAnimation(u8 *);
int IsTutorialScriptDone(ScriptState *), ExecuteScriptCommand(u8 *, int);
}

extern "C" void UpdateScriptInterpreter(u8 *script) {
  UpdateChildWidgetsWithTime(script);
  ScriptState *state = &target_021cc990;
  if (IsTutorialScriptDone(state))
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
    result = ExecuteScriptCommand(script, *operation);
    if (flags->skipAdvance) {
      u8 bits = script[0xe4];
      bits &= ~(1u << 4);
      script[0xe4] = bits;
    } else {
      if (!script[0xd5])
        AdvanceScriptCommand(state);
      if (!result && *operation != 2 && !IsTutorialScriptDone(state))
        break;
    }
  } while (!script[0xd5]);
  if (flags->input)
    UpdateScriptTouchInputAnimation(script);
}
