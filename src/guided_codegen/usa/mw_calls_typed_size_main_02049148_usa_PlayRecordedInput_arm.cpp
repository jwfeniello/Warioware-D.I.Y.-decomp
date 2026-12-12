/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordedInput main_02049148_usa_PlayRecordedInput
#define gTouchInput target_020c97d8
#define FreeHeapLocked target_0200274c
#define ResolveScriptVariableOperandS32 target_0204ce94
#define LoadTwoResources target_0200136c
#define StartTouchPlayback target_02005ae8
#define ReadScriptedTouchPosition target_0204d0bc
#define ClearField814 target_02005b48
#define ReadFileIntoBuffer target_02001248
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct InputRecording {
  u8 *file;
  unsigned kind;
};
extern "C" {
extern u8 gTouchInput[], target_020c28c4[];
extern InputRecording target_020b8470[];
void FreeHeapLocked(void *), LoadTwoResources(u8 *),
    StartTouchPlayback(u8 *, void *, unsigned, int, int, int),
    ReadScriptedTouchPosition(u8 *), ClearField814(u8 *);
u8 *ReadFileIntoBuffer(u8 *, int, unsigned *);
}
extern "C" int PlayRecordedInput(u8 *script) {
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    script[0xd5] = 1;
    int id = 0, x = 0, y = 0;
    ResolveScriptVariableOperandS32(script, &id, command + 4);
    ResolveScriptVariableOperandS32(script, &x, command + 12);
    ResolveScriptVariableOperandS32(script, &y, command + 20);
    if (id < 71) {
      if (*(u8 **)(script + 0x308)) {
        FreeHeapLocked(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(unsigned *)(script + 0xe0) = 0;
      LoadTwoResources(target_020c28c4);
      *(u8 **)(script + 0x308) = ReadFileIntoBuffer(target_020b8470[id].file, 0,
                                                 (unsigned *)(script + 0xe0));
      *(unsigned *)(script + 0xe0) >>= 3;
      script[0xdc] = target_020b8470[id].kind;
      StartTouchPlayback(gTouchInput, *(u8 **)(script + 0x308),
                      *(unsigned *)(script + 0xe0), script[0xdc], x, y);
      if (((unsigned)script[0xe4] << 30) >> 31)
        ReadScriptedTouchPosition(script);
    }
    return 0;
  }
  if (*(int *)(gTouchInput + 0x814) == 1) {
    script[0x21] &= ~1;
    return 0;
  }
  ClearField814(gTouchInput);
  if (*(u8 **)(script + 0x308)) {
    FreeHeapLocked(*(u8 **)(script + 0x308));
    *(u8 **)(script + 0x308) = 0;
  }
  script[0xd5] = 0;
  return 0;
}
