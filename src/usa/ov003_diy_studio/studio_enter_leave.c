#include "wwdiy/diy_studio.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

void SetUpStudioScene(DiyStudio *studio);
void ShutdownStudioScene(DiyStudio *studio);

/* Calls ShutdownStudioScene (a callback slot of the scene). */
void CallShutdownStudioScene(DiyStudio *studio) {
    ShutdownStudioScene(studio);
}

/* Calls SetUpStudioScene (a callback slot of the scene). */
void CallSetUpStudioScene(DiyStudio *studio) {
    SetUpStudioScene(studio);
}

/* Ends the studio scene (STUDIO_CALLBACK_LEAVE, after the back button's
 * fade-out); probably back to the scene it came from, the main menu. */
void LeaveStudio(DiyStudio *studio) {
    ReturnToPreviousScene(studio->base.manager);
}

/* Opens the selected option's screen (STUDIO_CALLBACK_ENTER_OPTION, after
 * the open button's fade-out). */
void EnterStudioOption(DiyStudio *studio) {
    switch (gStudioSelection) {
    case STUDIO_OPTION_MAKERMATIC:
        RequestSceneMode(studio->base.manager, SCENE_MODE_MAKE_SLOTS);
        gEditLock = 0;
        return;
    case STUDIO_OPTION_DIY_DATA:
        RequestSceneMode(studio->base.manager, SCENE_MODE_DIY_DATA);
        return;
    case STUDIO_OPTION_MESSAGE_BOARD:
        RequestSceneMode(studio->base.manager, SCENE_MODE_MESSAGE_BOARD);
        return;
    }
}
