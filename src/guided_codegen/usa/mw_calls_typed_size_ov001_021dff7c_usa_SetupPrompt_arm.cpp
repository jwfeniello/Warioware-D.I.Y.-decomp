/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskToSetSystemDate ov001_021dff7c_usa_SetupPrompt
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/main_menu.h"
extern "C" {
extern MemberCallbackRecord gMainMenuCallbacks[];
}
/* When the player says the date and time are wrong
 * (MAIN_MENU_CALLBACK_SET_DATE): asks them to set the system's date and
 * time; its button fades out and turns the system off
 * (MAIN_MENU_CALLBACK_FADE_TO_OFF). */
extern "C" void AskToSetSystemDate(MainMenu *menu) {
  SizePromptToText((u8 *)menu, menu->windowTilemap.bytes,
                   GetMessageString(gMessageBank, MAIN_MENU_MESSAGE(MAIN_MENU_MESSAGE_SET_DATE)),
                   MAIN_MENU_PROMPT_WIDTH, MAIN_MENU_PROMPT_ARGS);
  MemberCallbackRecord onClose;
  onClose = gMainMenuCallbacks[MAIN_MENU_CALLBACK_FADE_TO_OFF];
  onClose.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA((u8 *)menu, onClose, gNoCallback);
}
