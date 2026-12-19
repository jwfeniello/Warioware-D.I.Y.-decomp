/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMaskShape main_02048130_usa_SetScriptWindowParameters
#define ReadScriptU16 target_0204c790
#define ReadScriptS16 target_0204c84c
#define MoveDisplayObjectTo target_0200f084
#define PlaceDisplayObject target_0200ef44
#define MoveBalloonPanel target_02044cf8
#define IsAnimationFinished target_02047940
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
short ReadScriptS16(u8 *, short *, const void *);
unsigned short ReadScriptU16(u8 *, unsigned short *, const void *);
void MoveDisplayObjectTo(u8 *, int, int, int, int), PlaceDisplayObject(u8 *, int, int);
}
extern "C" {
int MoveBalloonPanel(u8 *, int, int, int, int), IsAnimationFinished(u8 *);
}
static inline void setPair(u8 *window, unsigned short a, unsigned short b) {
  *(unsigned short *)(window + 0x1a) = a;
  *(unsigned short *)(window + 0x1c) = b;
}

extern "C" int ScriptCmdMaskShape(u8 *script) {
  if (!(*(u8 **)(script + 0x124)))
    return 1;
  u8 *command = (u8 *)&gScriptCommand;
  unsigned short first = 0, second = 0, ticks = 0;
  u8 mode = 0;
  ReadScriptU16(script, &first, command + 4);
  ReadScriptU16(script, &second, command + 12);
  ReadScriptU16(script, &ticks, command + 20);
  ReadScriptU8(script, &mode, command + 28);
  if (mode < 5)
    (*(u8 **)(script + 0x124))[0xca] = mode;
  else if (!ticks)
    (*(u8 **)(script + 0x124))[0xca] = 3;
  else
    (*(u8 **)(script + 0x124))[0xca] = 1;
  setPair((*(u8 **)(script + 0x124)), first, second);
  *(unsigned short *)((*(u8 **)(script + 0x124)) + 0xcc) = ticks;
  return 1;
}
