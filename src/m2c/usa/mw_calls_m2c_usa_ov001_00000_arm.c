/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveMainMenu ov001_021df9e4_usa_m2c
#define CallFreeMainMenuResources ov001_021dea6c_usa_m2c
#define PowerOffForDateChange ov001_021df9f4_usa_m2c
#define SaveMainMenuDate ov001_021e010c_usa_m2c
#define FreeMainMenuResources target_021df56c
#define ReturnToPreviousScene target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define TerminateAndHalt target_0209bbe4
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/main_menu.h"
#include "wwdiy/save.h"

 ReturnToPreviousScene();
 CommitSaveWithWorkerSync();
 TerminateAndHalt();
 FreeMainMenuResources();
extern SaveManager gSaveManager;

/* Ends the main menu scene (MAIN_MENU_CALLBACK_LEAVE, after the back
 * button's fade-out); probably back to the title screen. */
void LeaveMainMenu(MainMenu *menu) {
    ReturnToPreviousScene(menu->base.manager);
}

/* Calls FreeMainMenuResources (a callback slot of the scene). */
void CallFreeMainMenuResources(void) {
    FreeMainMenuResources();
}

/* Turns the system off (MAIN_MENU_CALLBACK_POWER_OFF, after the player was
 * told to set the system date and time). */
void PowerOffForDateChange(void) {
    TerminateAndHalt();
}

/* Writes the save (MAIN_MENU_CALLBACK_SAVE, when the player confirms the
 * date and time again). */
void SaveMainMenuDate(void) {
    CommitSaveWithWorkerSync(&gSaveManager);
}
