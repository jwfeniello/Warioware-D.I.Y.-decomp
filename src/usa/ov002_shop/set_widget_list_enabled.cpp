#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Bit 7 of the control flags (SCENE_CONTROL_LOCKED) as a bit field. */
struct LockBits {
  u8 spare : 7, locked : 1;
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
void SetControlVisibility(ShopControl *, int);
void PlayMotionWithCallback(ShopControl *, int, MemberCallbackRecord);
}

/* Enables or disables a widget list: shows it when `active`, locks it when
 * not, clears its callbacks at 0xAC and 0xB4 (done), and hands `active`
 * and `callback` to PlayMotionWithCallback. The scene is not used. */
extern "C" void SetWidgetListEnabled(void *scene, ShopControl *widget, int active,
                                     MemberCallbackRecord callback) {
  if (active)
    SetControlVisibility(widget, 1);
  ((LockBits *)&widget->flags)->locked = !active;
  *(MemberCallbackRecord *)&widget->callbackAC = gNoCallback;
  *(MemberCallbackRecord *)&widget->done = gNoCallback;
  PlayMotionWithCallback(widget, active, callback);
}
