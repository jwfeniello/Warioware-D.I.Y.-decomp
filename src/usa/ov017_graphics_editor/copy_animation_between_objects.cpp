#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void PlayMotionWithCallback(GraphicsWidgetList *, int, MemberCallbackRecord);
}

#define CALLBACK_AFTER_COPY 49 /* FinishArtCopy */

/* "Yes" action of the copy prompt (table entry 53): copies the animation
 * chosen in the selector (selector object) over the chosen animation of
 * the chosen object with CopyObjectAnimation, unless both are the same and
 * the object's only animation. When the object has a single animation it
 * is cleared first. Between objects of different size the offset of the
 * frames comes from the resize cursor's origin and 8 px per size step of
 * difference. Then
 * clears the callbacks of sourceNameList, the frame panel and costList and
 * starts the fade control in mode 2 with FinishArtCopy
 * at its end. */
extern "C" void CopyAnimationBetweenObjects(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveManagerHigh.game;
  if (!(CountObjectArts(*game, gGraphicsMenuObject) == 1 &&
        gGraphicsMenuObject == gGraphicsSelectorObject &&
        gGraphicsMenuAnimation == menu->animation)) {
    if (CountObjectArts(*game, gGraphicsMenuObject) == 1)
      DeleteObjectAnimation(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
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
  PlayMotionWithCallback(&menu->sourceNameList, 0, gNoCallback);
  PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
  PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
  StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
  MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_AFTER_COPY];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->fadeCallback = cb;
}
