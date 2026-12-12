/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissPromptWindow_02035e38 main_02035e38_usa_DismissPromptWindow
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define DrawTiledWindow target_0200910c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "src/guided_codegen/usa/prompt_window.h"
extern "C" {
extern MemberCallbackRecord target_020c1478[];
void PlaySoundEffect(u8 *, int), FillTilemapRange(PromptLayer *, int),
    DrawTiledWindow(PromptLayer *, int, int, int, int, int);
}

extern "C" void DismissPromptWindow_02035e38(u8 *scene) {
  PromptLayer *layer;
  int x;
  int y;
  int width;
  int height;
  int color;
  SetControlVisibility(scene + 0x274, 0);
  SetControlVisibility(scene + 0x3e4, 0);
  if (*(u8 **)(scene + 0x150))
    SetControlVisibility(*(u8 **)(scene + 0x150), 0);
  layer = &target_021a0ae4;
  height = *(unsigned short *)(scene + 0x136);
  color = *(int *)(scene + 0x140);
  y = *(short *)(scene + 0x132);
  width = *(unsigned short *)(scene + 0x134);
  x = *(short *)(scene + 0x130);
  FillTilemapRange(layer, 0);
  if (width && height)
    DrawTiledWindow(layer, x, y, width, height, color);
  if ((*(PromptCallback *)(scene + 0x180)))
    ((*(PromptReceiver **)(scene + 0x154))
         ->*(*(PromptCallback *)(scene + 0x180)))(scene + 0x19c);
  *(int *)(scene + 0x1a8) = 0;
  MemberCallbackRecord next = target_020c1478[44];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x1f8) = next;
  PlaySoundEffect(scene + 0x120, 8);
  PlaySoundEffect(scene + 0x120, *(short *)(scene + 0x196));
}
