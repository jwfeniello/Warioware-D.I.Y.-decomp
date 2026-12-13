/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDateTimeAgain ov001_021e0080_usa_UpdateSceneControls
#define gNoCallback target_020bfc00
#define ShowDateTimeQuestion target_021e014c
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/main_menu.h"
extern "C" {
extern MemberCallbackRecord gMainMenuCallbacks[];
void ShowDateTimeQuestion(MainMenu *);
}
/* Asks again whether the date and time are right
 * (MAIN_MENU_CALLBACK_ASK_DATE, after the "different system" notice): a
 * two-button prompt whose first button writes the save
 * (MAIN_MENU_CALLBACK_SAVE) and whose second asks the player to set the
 * date (MAIN_MENU_CALLBACK_SET_DATE_2). */
extern "C" void AskDateTimeAgain(MainMenu *menu) {
  ShowDateTimeQuestion(menu);
  MemberCallbackRecord onFirst, onSecond;
  onSecond = gMainMenuCallbacks[MAIN_MENU_CALLBACK_SET_DATE_2];
  onSecond.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onFirst = gMainMenuCallbacks[MAIN_MENU_CALLBACK_SAVE];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)menu, 0, onFirst, onSecond, gNoCallback,
                                  gNoCallback, gNoCallback);
}
