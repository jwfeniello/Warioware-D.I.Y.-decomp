/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMask main_02047e20_usa_RunWindowTransition
#define gScreens target_020c94f4
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCGTSEditor target_020c27c8
#define gTypeInfoCRTEditor target_020c2840
#define ReadScriptS16 target_0204c84c
#define StartMaskTransition target_020463c0
#define RestoreMaskDisplay target_02046a2c
#define ReadScriptBoolean target_0204c52c
#define gScriptCommand target_021cc998
/* NAMES END */
#include "generated/script_command.h"
/* This file does not include wwdiy/menu_ui.h: through it gScreens is
 * declared as scene.h's ScreenSettings array, and reaching the window
 * enable words through a cast of it compiles to different registers. It
 * declares gScreens as a struct object instead, and its own views of
 * EventProc and MenuMask (menu_ui.h) with the fields it uses. */

/* The window enable words of MenuDisplayWindows (menu_ui.h): main screen
 * 0x114, sub screen 0x23C; bit 0 window 0, bit 1 window 1. */
struct DisplayMasks {
  u8 pad[0x114];
  int main;
  u8 gap[0x124];
  int sub;
};
/* MaskBits (menu_ui.h). */
struct WindowFlags {
  u8 mainScreen : 1, window0 : 1, enabled : 1, rest : 5;
};
/* The part of MenuMask this command uses. */
struct Mask {
  u8 pad0[0xc8];
  WindowFlags bits;  /* 0xC8 */
  u8 mode;           /* 0xC9 enum MaskMode; 0 idle */
  u8 padCA[0xd4 - 0xca];
  void *rowTarget;   /* 0xD4 */
};
/* The part of EventProc this command uses. */
struct Proc {
  u8 pad0[8];
  u8 *parent;        /* 0x08 list.parent, the scene */
  u8 pad0C[0xd5 - 0xc];
  u8 waiting;        /* 0xD5 */
  u8 padD6[0x124 - 0xd6];
  Mask *mask;        /* 0x124 */
};
extern "C" {
extern DisplayMasks gScreens;
/* RTTI of two scene classes the processor's parent is cast to (the first
 * is ov018's, whose LoadUpperScoreBackground and OpenScriptTextWindow are
 * called). */
extern u8 gTypeInfoCGTSEditor[], gTypeInfoCRTEditor[];
void LoadUpperScoreBackground(u8 *), OpenScriptTextWindow(u8 *, int);
short ReadScriptS16(u8 *, short *, const void *);
void StartMaskTransition(Mask *, int, int, int), RestoreMaskDisplay(Mask *);
}
/* Operand i of the current command (ScriptCommand.operands[i]), from the
 * command's address held in a register. */
#define OPERAND(command, i) ((command) + 4 + 8 * (i))
#define MASK_OPENING 1
#define MASK_CLOSING 2
/* A byte of the second scene class, cleared while the mask runs. */
#define SCENE_BYTE_22458 0x22458

/* Script command 9: opens or closes the mask (operand 0) over `duration`
 * frames from or to `scale` times its size (operands 1 and 2; -1 for a
 * scale that covers the screen, StartMaskTransition), drawing the
 * shape unless operand 3 skips it. While it runs the mask's display window
 * is enabled and the scene is told (by class: ov018's text window off, or
 * a byte cleared); after a close the window is disabled, the display
 * settings restored and the scene told again. Returns 0 while the mask
 * moves; 1 at once without a mask. */
extern "C" int ScriptCmdMask(Proc *proc) {
  if (!proc->mask)
    return 1;
  u8 *command = (u8 *)&gScriptCommand;
  u8 open = 1;
  ReadScriptBoolean((u8 *)proc, &open, OPERAND(command, 0));
  if (!proc->waiting) {
    proc->waiting = 1;
    short duration = 0, scale = 1;
    u8 skip = 0;
    ReadScriptS16((u8 *)proc, &duration, OPERAND(command, 1));
    ReadScriptS16((u8 *)proc, &scale, OPERAND(command, 2));
    ReadScriptBoolean((u8 *)proc, &skip, OPERAND(command, 3));
    int mode = open ? MASK_OPENING : MASK_CLOSING;
    {
      u8 *object = proc->parent;
      if (object)
        object = __dynamic_cast(object, gTypeInfoCDisplayObject, gTypeInfoCGTSEditor, -1);
      if (object) {
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 0);
      }
    }
    {
      u8 *object = proc->parent;
      if (object)
        object = __dynamic_cast(object, gTypeInfoCDisplayObject, gTypeInfoCRTEditor, -1);
      if (object)
        object[SCENE_BYTE_22458] = 0;
    }
    proc->mask->bits.enabled = !skip;
    StartMaskTransition(proc->mask, mode, duration, scale);
    if (!skip) {
      Mask *w = proc->mask;
      if (w->rowTarget) {
        int bits = w->bits.window0 ? 1 : 2;
        if (w->bits.mainScreen)
          gScreens.main |= bits;
        else
          gScreens.sub |= bits;
      }
    }
  }
  Mask *w = proc->mask;
  if (w->mode)
    return 0;
  if (!open) {
    if (w && w->rowTarget) {
      int bits = w->bits.window0 ? 1 : 2;
      if (w->bits.mainScreen)
        gScreens.main &= ~bits;
      else
        gScreens.sub &= ~bits;
      RestoreMaskDisplay(proc->mask);
    }
    {
      u8 *object = proc->parent;
      if (object)
        object = __dynamic_cast(object, gTypeInfoCDisplayObject, gTypeInfoCGTSEditor, -1);
      if (object) {
        LoadUpperScoreBackground(object);
        OpenScriptTextWindow(object, 1);
      }
    }
    {
      u8 *object = proc->parent;
      if (object)
        object = __dynamic_cast(object, gTypeInfoCDisplayObject, gTypeInfoCRTEditor, -1);
      if (object)
        object[SCENE_BYTE_22458] = 1;
    }
  }
  proc->waiting = 0;
  return 0;
}
