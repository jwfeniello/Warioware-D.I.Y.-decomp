/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define button_taskRelease ov030_02229bf0_usa_RecoveredRoutine
#define gDwcUtilButton target_02255668
#define DWCi_CELLlGetObj target_02242408_a2
#define button_disp target_02229838_a1
#define DWCi_CELLlSetPriority target_02242630_a3
#define DWCi_CEINlSet target_02242718_a3
#define DWCi_TSKlDelete target_02244c28_a2
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern s32 DWCi_CELLlGetObj(void *, s32);
extern u8 target_0224e570[];           /* a number for each button, 2 in a layout; probably its cell */
extern u8 target_0224e58c[];           /* how many buttons a layout has */
extern DwcUtilButton *gDwcUtilButton;
extern void button_disp(s32);
extern void DWCi_CELLlSetPriority(void *, s32, s32);
extern void DWCi_CEINlSet(s32, s32, void *);
extern void DWCi_TSKlDelete(s32, void *);

/* 16 frames after a button was pushed: the buttons look as usual again, at
 * the bottom (y 168); the task ends if it was asked to. */
void button_taskRelease(void *task)
{
  u8 count;
  u8 palette;
  void *object;
  int i;

  gDwcUtilButton->frames = gDwcUtilButton->frames + 1;
  if (gDwcUtilButton->frames < 0x10) {
    return;
  }
  count = target_0224e58c[gDwcUtilButton->layout];
  i = 0;
  if (count != 0) {
    do {
      palette = target_0224e570[i + (u32)gDwcUtilButton->layout * 2];
      u32 paletteArg = (u32)palette;
      object = (void *)DWCi_CELLlGetObj(gDwcUtilButton->cells[i],0);
      DWCi_CEINlSet(0, paletteArg, object);
      DWCi_CELLlSetPriority(gDwcUtilButton->cells[i],-1,1);
      i = i + 1;
    } while (i < (int)(u32)count);
  }
  button_disp(0xa8);
  gDwcUtilButton->frames = 0;
  *(u8 *)&gDwcUtilButton->pushed = 0xff;
  if (gDwcUtilButton->releasing == 0) {
    return;
  }
  gDwcUtilButton->releasing = 0;
  DWCi_TSKlDelete(0,task);
  return;
}
