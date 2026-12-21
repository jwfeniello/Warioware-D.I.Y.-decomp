#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;

extern s32 LoadFile(s32, s32);
extern s32 SetRomDirectory(s32);
extern s32 FreeHeapLocked(s32);
/* data_020b7d94: the names of the tutorial files, "TutG1_1.E" ... */
extern const char *gTutorialFileNames[];
/* LoadTutorialFile_data_020c1474: "E", probably the folder of the files */
extern u8 target_020c1474[];

/* Loads the script's tutorial file (`file`), freeing the one loaded
 * before, and counts its commands up to the first one whose opcode is 0
 * or TUTORIAL_OP_END. */
void LoadTutorialFile(TutorialScript *script)

{
  void *commands;
  int opcode;

  if (script->commands != (void *)0x0) {
    FreeHeapLocked((int)script->commands);
    script->commands = (void *)0x0;
  }
  SetRomDirectory(((u32)target_020c1474));
  commands = (void *)LoadFile((s32)gTutorialFileNames[script->file], 0);
  script->commands = commands;
  script->count = 0;
  for (;;) {
    opcode = script->commands[script->count].opcode;
    if (opcode == 0 || opcode == TUTORIAL_OP_END)
      break;
    ++script->count;
  }
}
