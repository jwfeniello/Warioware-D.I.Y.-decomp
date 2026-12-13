/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShutdownStudioScene ov003_021de7cc_usa_m2c
#define CallSetUpStudioScene ov003_021de7d8_usa_m2c
#define LeaveStudio ov003_021df3b0_usa_m2c
#define EnterStudioOption ov003_021df2cc_usa_m2c
#define RequestSceneMode target_02002298
#define SetUpStudioScene target_021de7e4
#define ShutdownStudioScene target_021def6c
#define ReturnToPreviousScene target_020022b0
#define gEditLock target_021a2c24
/* NAMES END */
#include "wwdiy/diy_studio.h"

void RequestSceneMode(void *manager, int mode);
void ReturnToPreviousScene(void *manager);
void SetUpStudioScene(DiyStudio *studio);
void ShutdownStudioScene(DiyStudio *studio);
/* The graphics editor's edit lock (docs/graphics_editor.md); the studio
 * clears it before it opens the MakerMatic. */
extern int gEditLock;
extern int gStudioSelection;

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
