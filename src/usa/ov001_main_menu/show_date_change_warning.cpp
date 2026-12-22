#include "generated/prompt_positions.h"
#include "wwdiy/main_menu.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
/* After the player confirmed the date and time on the first start
 * (MAIN_MENU_CALLBACK_DATE_WARNING): shows the warning about changing the
 * system date in a window with no buttons, marks the save as started
 * (SAVE_FLAG_STARTED) and writes it. */
extern "C" void ShowDateChangeWarning(MainMenu *menu) {
  int message = GetMessageString(gMessageBank, MAIN_MENU_MESSAGE(MAIN_MENU_MESSAGE_DATE_WARNING));
  SizePromptToText((u8 *)menu, menu->windowTilemap.bytes, message, MAIN_MENU_PROMPT_WIDTH,
                   MAIN_MENU_PROMPT_ARGS);
  ShowPromptSingleA((u8 *)menu, gNoCallback, gNoCallback);
  *(int *)(gSaveFlags) = (*(int *)(gSaveFlags) | SAVE_FLAG_STARTED);
  WriteSaveAndWait(gSaveManager);
}
