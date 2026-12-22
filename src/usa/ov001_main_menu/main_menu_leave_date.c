#include "wwdiy/main_menu.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"

 ReturnToPreviousScene();
 WriteSaveAndWait();
 PM_ForceToPowerOff();
 FreeMainMenuResources();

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
    PM_ForceToPowerOff();
}

/* Writes the save (MAIN_MENU_CALLBACK_SAVE, when the player confirms the
 * date and time again). */
void SaveMainMenuDate(void) {
    WriteSaveAndWait(&gSaveManager);
}
