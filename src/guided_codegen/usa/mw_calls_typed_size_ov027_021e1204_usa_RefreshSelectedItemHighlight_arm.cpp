/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSelectedItemHighlight ov027_021e1204_usa_RefreshSelectedItemHighlight
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[];
void UpdateAnimationTimer(u8 *), SetEntryAnimation(u8 *, int, int);
}

extern "C" void RefreshSelectedItemHighlight(u8 *s) {
  for (int i = 0; i < (*(u8 **)(gSaveManagerHigh + 0xb2c))[0x102]; i++) {
    u8 *widget = s + 0x59b0 + i * 368;
    UpdateAnimationTimer(widget + 36);
    if (i == *(int *)(s + 0xd160))
      SetEntryAnimation(widget, 0, 1);
    else
      SetEntryAnimation(widget, 0, 0);
  }
}
