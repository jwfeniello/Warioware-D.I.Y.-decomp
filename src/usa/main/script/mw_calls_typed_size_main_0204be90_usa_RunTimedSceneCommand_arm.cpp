/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShopSpeaker main_0204be90_usa_RunTimedSceneCommand
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
#define ReadScriptBoolean target_0204c52c
#define gTypeInfoCShop target_020c2828
/* NAMES END */
#include "wwdiy/script_commands.h"

#define SPEAKER_WAIT_FRAMES 60
extern "C" void target_021ed090(void *shop, int picture, int atOnce); /* ov002, probably SetShopkeeper */

/* SCRIPT_OP_SHOP_SPEAKER: changes who stands behind the shop's counter (0 Abby, 4
 * Wario) and waits 60 frames, unless it is to happen at once. Operands: picture,
 * [at once]. */
extern "C" int ScriptCmdShopSpeaker(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 picture = 0;
  u8 atOnce = 0;
  ReadScriptU8(proc, &picture, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &atOnce, SCRIPT_OPERAND(command, 1));
  if (!proc->waiting) {
    SCENE_AS(void, shop, proc, gTypeInfoCShop);
    if (shop) {
      target_021ed090(shop, picture, atOnce);
      proc->list.timer = 0;
      proc->waiting = 1;
      return 0;
    }
  }
  if (!atOnce && proc->list.timer < SCRIPT_FRAMES(SPEAKER_WAIT_FRAMES))
    return 0;
  proc->waiting = 0;
  return 0;
}
