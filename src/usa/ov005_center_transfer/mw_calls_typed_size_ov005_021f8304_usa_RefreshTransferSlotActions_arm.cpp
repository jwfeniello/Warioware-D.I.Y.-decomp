/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFriendButtons ov005_021f8304_usa_RefreshTransferSlotActions
#define SetFooterButton target_0220185c
#define JumpObjectMotionToMiddle target_0200e460
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern int gCenterFriendRow, gCenterFriendPage;
extern CenterWork *gCenterWork;
void SetFooterButton(CenterScene *, int button, int shown, int atOnce),
    JumpObjectMotionToMiddle(MenuSprite *);
}

/* &scene->footerButtons[button]; the plain form adds the offset in two steps
 * instead of three, so the scene comes in as bytes. */
struct ButtonBytes {
  unsigned char bytes[sizeof(MenuSprite)];
};
#define FOOTER_BUTTON(scene, button) \
  (MenuSprite *)(((ButtonBytes *)((scene) + 0x4adc))[button].bytes)

#define scene ((CenterScene *)bytes)

/* The buttons of the friend roster: Delete and Change for a registered
 * friend, the two ways of registering for an empty entry. */
extern "C" void ShowFriendButtons(unsigned char *bytes) {
  SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
  SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
  SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
  SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
  if (gCenterFriendRow < 0)
    return;
  if (CENTER_FRIEND(gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE)->friendUsed[0]) {
    scene->footerCallbacks[CENTER_BUTTON_DELETE] = gCenterSteps[35] /* AskDeleteFriend */;
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_CHANGE] = gCenterSteps[12] /* PressFriendChange */;
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 1, 0);
    if (scene->quietButtons) {
      JumpObjectMotionToMiddle(FOOTER_BUTTON(bytes, CENTER_BUTTON_DELETE));
      JumpObjectMotionToMiddle(FOOTER_BUTTON(bytes, CENTER_BUTTON_CHANGE));
    }
  } else {
    scene->footerCallbacks[CENTER_BUTTON_REGISTER_CODE] = gCenterSteps[145] /* PressFriendRegisterCode */;
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_REGISTER_WIRELESS] = gCenterSteps[144] /* PressRegisterWireless */;
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 1, 0);
    if (scene->quietButtons) {
      JumpObjectMotionToMiddle(FOOTER_BUTTON(bytes, CENTER_BUTTON_REGISTER_CODE));
      JumpObjectMotionToMiddle(FOOTER_BUTTON(bytes, CENTER_BUTTON_REGISTER_WIRELESS));
    }
  }
}
