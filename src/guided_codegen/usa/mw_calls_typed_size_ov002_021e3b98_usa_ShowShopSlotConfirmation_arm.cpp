/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDeleteStageScores ov002_021e3b98_usa_ShowShopSlotConfirmation
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define HasNonEmptyShopSlotEntry target_021e97a4
#define IsValidSlotIndex target_021de4e0
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
extern int gShopSlot;
extern u8 gMessageBank[];
int HasNonEmptyShopSlotEntry(ShopScene *, int), IsValidSlotIndex(int),
    GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int),
    ShowPromptChoice2(ShopScene *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord);
}

/* Press callback of the stage plate's delete button (steps 33 and 59): for
 * a stage (gShopSlot 0-21) that has a score and is not one of stages 0-8,
 * presses the button and asks "Delete high scores?" in the prompt window
 * (frame windowTilemap2); its first button runs SaveCurrentSelection
 * (SHOP_STEP_CLEAR_SCORES). */
extern "C" void AskDeleteStageScores(ShopScene *scene, int button) {
  int stage = gShopSlot;
  if (stage < 0 || stage >= SHOP_STAGES || !HasNonEmptyShopSlotEntry(scene, stage) ||
      IsValidSlotIndex(gShopSlot))
    return;
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  int message = GetMessageString(gMessageBank, SHOP_MSG_DELETE_SCORES);
  SizePromptToText(scene, &scene->windowTilemap2, message, 0x300, 1, MENU_PROMPT_OPEN_SOUND,
                   MENU_PROMPT_CLOSE_SOUND, 20);
  MemberCallbackRecord onFirst = gShopSteps[SHOP_STEP_CLEAR_SCORES];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, onFirst, gNoCallback, gNoCallback, gNoCallback,
                                  gNoCallback);
}
