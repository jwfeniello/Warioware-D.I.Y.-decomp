/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyAnimationBetweenObjects ov017_021fb010_usa_CopyAnimationBetweenObjects
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsSelectorObject target_021a2ba4
#define CopyObjectAnimation target_0202f5e8
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define GetObjectSize target_02030fec
#define CountObjectAnimations target_02031408
#define gSaveManagerHigh target_021cad24
#define ClearObjectAnimationEntry target_0203039c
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
int GetObjectSize(u8 *, int), CountObjectAnimations(u8 *, int);
void ClearObjectAnimationEntry(u8 *, int, int),
    /* (game, source object, destination object, source animation,
     *  destination animation, 1, x offset, y offset) */
    CopyObjectAnimation(u8 *, int, int, int, int, int, int, int),
    SetAnimationCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    ShowControlWithParams(void *, int, int, int, int);
}

#define CALLBACK_AFTER_COPY 49 /* ResetAndPlayAnimation_021f8c04 */

/* "Yes" action of the copy prompt (table entry 53): copies the animation
 * chosen in the selector (selector object) over the chosen animation of
 * the chosen object with CopyObjectAnimation, unless both are the same and
 * the object's only animation. When the object has a single animation it
 * is cleared first. Between objects of different size the offset of the
 * frames comes from the resize cursor's origin and 8 px per size step of
 * difference. Then
 * clears the callbacks of sourceNameList, the frame panel and costList and
 * starts the fade control in mode 2 with ResetAndPlayAnimation_021f8c04
 * at its end. */
extern "C" void CopyAnimationBetweenObjects(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveManagerHigh.game;
  if (!(CountObjectAnimations(*game, gGraphicsMenuObject) == 1 &&
        gGraphicsMenuObject == gGraphicsSelectorObject &&
        gGraphicsMenuAnimation == menu->animation)) {
    if (CountObjectAnimations(*game, gGraphicsMenuObject) == 1)
      ClearObjectAnimationEntry(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
    int dest = GetObjectSize(*game, gGraphicsMenuObject);
    int source = GetObjectSize(*game, gGraphicsSelectorObject);
    if (dest == source)
      CopyObjectAnimation(*game, gGraphicsSelectorObject, gGraphicsMenuObject,
                      menu->animation, gGraphicsMenuAnimation, 1, 0, 0);
    else if (dest < source) {
      int shift = (source - dest) * 8;
      CopyObjectAnimation(*game, gGraphicsSelectorObject, gGraphicsMenuObject,
                      menu->animation, gGraphicsMenuAnimation, 1,
                      menu->resizeWidgets[RESIZE_CURSOR].originX + shift,
                      menu->resizeWidgets[RESIZE_CURSOR].originY + shift);
    } else {
      int shift = (source - dest) * 8;
      CopyObjectAnimation(*game, gGraphicsSelectorObject, gGraphicsMenuObject,
                      menu->animation, gGraphicsMenuAnimation, 1,
                      shift - menu->resizeWidgets[RESIZE_CURSOR].originX,
                      shift - menu->resizeWidgets[RESIZE_CURSOR].originY);
    }
  }
  SetAnimationCallback(&menu->sourceNameList, 0, gNoCallback);
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  ShowControlWithParams(menu->fadeControl, 2, 16, 1, 1);
  MemberCallbackRecord cb = target_02205524[CALLBACK_AFTER_COPY];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->fadeCallback = cb;
}
