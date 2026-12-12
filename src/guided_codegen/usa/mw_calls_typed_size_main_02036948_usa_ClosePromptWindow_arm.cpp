/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClosePromptWindow_02036948 main_02036948_usa_ClosePromptWindow
#define SetCircleWindow target_02037f5c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/prompt_window.h"

extern "C" void ClosePromptWindow_02036948(u8 *scene) {
  int width, height;
  PromptLayer *layer = &target_021a0ae4;
  int frame = (*(int *)(scene + 0x1a8) >> 12) + 1;
  height = *(unsigned short *)(scene + 0x136);
  width = *(unsigned short *)(scene + 0x134);
  int y = *(short *)(scene + 0x132);
  int x = *(short *)(scene + 0x130);
  int color = *(int *)(scene + 0x140);
  int maxSize = width >= height ? width : height;
  int limit = maxSize / 2;
  SetCircleWindow(scene, limit - frame, x, y, width, height, (u8 *)layer,
                  color);
  if (frame - 1 == limit) {
    SetControlVisibility(scene + 0x19c, 0);
    *(PromptCallback *)(scene + 0x1f8) = target_020bfc00;
    if ((*(PromptCallback *)(scene + 0x160)))
      ((*(PromptReceiver **)(scene + 0x154))
           ->*(*(PromptCallback *)(scene + 0x160)))(scene + 0x19c);
  }
}
