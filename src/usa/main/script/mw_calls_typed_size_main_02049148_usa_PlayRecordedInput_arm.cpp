/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPlayTouch main_02049148_usa_PlayRecordedInput
#define gTouchInput target_020c97d8
#define gTouchRecordings target_020b8470
#define FreeHeapLocked target_0200274c
#define ReadScriptS32 target_0204ce94
#define SetRomDirectory target_0200136c
#define StartTouchPlayback target_02005ae8
#define MoveHandToNextTouch target_0204d0bc
#define StopTouchPlayback target_02005b48
#define ReadFileIntoBuffer target_02001248
#define gScriptCommand target_021cc998
/* NAMES END */
#include "generated/script_command.h"
struct InputRecording {
  u8 *file;
  unsigned kind;
};
extern "C" {
extern u8 gTouchInput[], target_020c28c4[];
extern InputRecording gTouchRecordings[];
void FreeHeapLocked(void *), SetRomDirectory(u8 *),
    StartTouchPlayback(u8 *, void *, unsigned, int, int, int),
    MoveHandToNextTouch(u8 *), StopTouchPlayback(u8 *);
u8 *ReadFileIntoBuffer(u8 *, int, unsigned *);
}
extern "C" int ScriptCmdPlayTouch(u8 *script) {
  if (!script[0xd5]) {
    u8 *command = (u8 *)&gScriptCommand;
    script[0xd5] = 1;
    int id = 0, x = 0, y = 0;
    ReadScriptS32(script, &id, command + 4);
    ReadScriptS32(script, &x, command + 12);
    ReadScriptS32(script, &y, command + 20);
    if (id < 71) {
      if (*(u8 **)(script + 0x308)) {
        FreeHeapLocked(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(unsigned *)(script + 0xe0) = 0;
      SetRomDirectory(target_020c28c4);
      *(u8 **)(script + 0x308) = ReadFileIntoBuffer(gTouchRecordings[id].file, 0,
                                                 (unsigned *)(script + 0xe0));
      *(unsigned *)(script + 0xe0) >>= 3;
      script[0xdc] = gTouchRecordings[id].kind;
      StartTouchPlayback(gTouchInput, *(u8 **)(script + 0x308),
                      *(unsigned *)(script + 0xe0), script[0xdc], x, y);
      if (((unsigned)script[0xe4] << 30) >> 31)
        MoveHandToNextTouch(script);
    }
    return 0;
  }
  if (*(int *)(gTouchInput + 0x814) == 1) {
    script[0x21] &= ~1;
    return 0;
  }
  StopTouchPlayback(gTouchInput);
  if (*(u8 **)(script + 0x308)) {
    FreeHeapLocked(*(u8 **)(script + 0x308));
    *(u8 **)(script + 0x308) = 0;
  }
  script[0xd5] = 0;
  return 0;
}
