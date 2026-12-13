/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDateChangeWarning ov001_021dfec4_usa_UpdateSceneControls
#define gSaveManager target_021a2d24
#define gSaveFlags target_021a5850
#define CommitSaveWithWorkerSync target_0202c25c
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/main_menu.h"
#include "wwdiy/save.h"
extern "C" {
extern u8 gSaveManager[];
/* gSaveManager + 0x2B2C, SaveRecord.flags, a symbol of its own. */
extern u8 gSaveFlags[];
void CommitSaveWithWorkerSync(u8 *);
}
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
  CommitSaveWithWorkerSync(gSaveManager);
}
