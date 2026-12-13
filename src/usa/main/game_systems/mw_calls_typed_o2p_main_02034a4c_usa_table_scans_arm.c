/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTutorialFile main_02034a4c_usa_table_scans
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define gTutorialFileNames target_020b7d94
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;

extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
/* data_020b7d94: the names of the tutorial files, "TutG1_1.E" ... */
extern const char *gTutorialFileNames[];
/* data_020c1474: "E", probably the folder of the files */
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
  LoadTwoResources(((u32)target_020c1474));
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
