#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
/* RTTI descriptors for __dynamic_cast: the control base class and the sprite
 * class the pressed control is cast to. */
extern u8 gTypeInfoCSprite[];
int IsShelfEntryInExtraSlot(Shelf *), HasShelfExtraItem(Shelf *);
void SaveShelfAndLeave(ShopScene *, u8 *), SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int), ShowPromptChoice2(ShopScene *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord);
}

/* Press callback of the shelf's done button (step 102), probably when an
 * editor opened the shop to place a new item: does nothing while
 * IsShelfEntryInExtraSlot holds for the shelf; else shows the button
 * pressed (animation 1) and, while an item still rests on the hand
 * (HasShelfExtraItem), plays PROMPT_SOUND_CHOSEN and asks "You will
 * lose the game resting on the hand. Is this OK?" (+ gShopKind) with
 * SaveShelfAndLeave on its first button
 * (SHOP_STEP_LOSE_HELD_ITEM); otherwise calls SaveShelfAndLeave
 * at once. */
extern "C" void FinishPlacingItem(ShopScene *scene, u8 *control) {
  if (IsShelfEntryInExtraSlot(&scene->shelf))
    return;
  u8 *sprite = control;
  if (control)
    sprite = __dynamic_cast(control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  SetEntryAnimation(sprite, 0, 1);
  if (HasShelfExtraItem(&scene->shelf)) {
    PlaySoundEffect(scene->base.sounds[0], PROMPT_SOUND_CHOSEN);
    int message = GetMessageString(gMessageBank, gShopKind + SHOP_MSG_LOSE_HELD_ITEM);
    SizePromptToText(scene, &scene->windowTilemap2, message, 0x300, 1, MENU_PROMPT_OPEN_SOUND,
                     MENU_PROMPT_CLOSE_SOUND, 20);
    MemberCallbackRecord onFirst = gShopSteps[SHOP_STEP_LOSE_HELD_ITEM];
    onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, 0, onFirst, gNoCallback, gNoCallback, gNoCallback,
                                    gNoCallback);
  } else {
    SaveShelfAndLeave(scene, control);
  }
}
