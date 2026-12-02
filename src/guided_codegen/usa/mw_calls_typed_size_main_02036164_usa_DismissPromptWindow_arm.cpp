#include "src/guided_codegen/usa/member_callback.h"
#include "src/guided_codegen/usa/prompt_window.h"
extern "C" {
extern MemberCallbackRecord target_020c1478[];
void target_02005ba4(u8 *, int), target_02008e20(PromptLayer *, int),
    target_0200910c(PromptLayer *, int, int, int, int, int);
}

extern "C" void main_02036164_usa_DismissPromptWindow(u8 *scene) {
  PromptLayer *layer;
  int x;
  int y;
  int width;
  int height;
  int color;
  target_0200ea20(scene + 0x9a4, 0);
  target_0200ea20(scene + 0xb14, 0);
  if (*(u8 **)(scene + 0x150))
    target_0200ea20(*(u8 **)(scene + 0x150), 0);
  layer = &target_021a0ae4;
  height = *(unsigned short *)(scene + 0x136);
  color = *(int *)(scene + 0x140);
  y = *(short *)(scene + 0x132);
  width = *(unsigned short *)(scene + 0x134);
  x = *(short *)(scene + 0x130);
  target_02008e20(layer, 0);
  if (width && height)
    target_0200910c(layer, x, y, width, height, color);
  if ((*(PromptCallback *)(scene + 0x180)))
    ((*(PromptReceiver **)(scene + 0x154))
         ->*(*(PromptCallback *)(scene + 0x180)))(scene + 0x19c);
  *(int *)(scene + 0x1a8) = 0;
  MemberCallbackRecord next = target_020c1478[39];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x1f8) = next;
  target_02005ba4(scene + 0x120, 7);
  target_02005ba4(scene + 0x120, *(short *)(scene + 0x196));
}
