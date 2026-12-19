/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishPlacingItem ov002_021e4300_usa_ShowShopRecordResult
#define gNoCallback target_020bfc00
#define SaveShelfAndLeave target_021e4448
#define __dynamic_cast target_020b6384
#define IsShelfEntryInExtraSlot target_02040060
#define HasShelfExtraItem target_02040038
#define gMessageBank target_021a2760
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define GetMessageString target_0200c3cc
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
extern int gShopKind;
extern u8 gMessageBank[];
/* RTTI descriptors for __dynamic_cast: the control base class and the sprite
 * class the pressed control is cast to. */
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
int IsShelfEntryInExtraSlot(Shelf *), HasShelfExtraItem(Shelf *),
    GetMessageString(u8 *, int);
u8 *__dynamic_cast(u8 *, u8 *, u8 *, int);
void SetEntryAnimation(u8 *, int, int), PlaySoundEffect(u8 *, int),
    SaveShelfAndLeave(ShopScene *, u8 *),
    SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int),
    ShowPromptChoice2(ShopScene *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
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
