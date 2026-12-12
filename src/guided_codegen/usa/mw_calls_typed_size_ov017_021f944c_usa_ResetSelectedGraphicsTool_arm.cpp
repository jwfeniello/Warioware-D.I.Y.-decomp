/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAnimationSourceSelector ov017_021f944c_usa_ResetSelectedGraphicsTool
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsSelectorObject target_021a2ba4
#define GetObjectFrameTileCount target_0203127c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsSelectorObject;                  /* object of the animation selector */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
int GetObjectFrameTileCount(u8 *, int);
void SetAnimationCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    ShowControlWithParams(void *, int, int, int, int);
}

#define CALLBACK_OPEN_SOURCE_SELECTOR 79 /* OpenAnimationSourceSelectorAndRefresh */

/* Starts the animation source selector (callback table entry 80, also
 * called by ConfirmAnimationRecordSlot): makes the chosen animation the
 * current one, stores the object's frame cost, turns off controlC84,
 * clears the frame panel and costList callbacks, sets the selector object
 * to -1 (OpenAnimationSourceSelector then picks the first other object)
 * and starts the fade control in mode 2 with
 * OpenAnimationSourceSelectorAndRefresh at its end. */
extern "C" void StartAnimationSourceSelector(GraphicsObjectMenu *menu) {
  gGraphicsMenuAnimation = menu->animation;
  menu->frameCost =
      GetObjectFrameTileCount(gSaveManagerHigh.game, gGraphicsMenuObject);
  menu->controlC84Flags &= ~1; /* turns controlC84 off */
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  gGraphicsSelectorObject = -1;
  ShowControlWithParams(menu->fadeControl, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_OPEN_SOURCE_SELECTOR].functionAddress,
                              target_02205524[CALLBACK_OPEN_SOURCE_SELECTOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->fadeCallback = p;
  }
}
