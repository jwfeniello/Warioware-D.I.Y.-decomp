#include "generated/prompt_positions.h"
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
