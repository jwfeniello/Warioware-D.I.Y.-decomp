/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressThemeDetails ov005_021f39b4_usa_OpenTransferRecordConfirmation
#define HighlightControl target_02201a5c
#define SetControlVisibility target_0200ea20
#define SetStoreShelfButtons target_021f5a68
#define ShowPromptSingleB target_02038600
#define SetPromptLayout target_02038880
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void HighlightControl(CenterScene *, void *, int pressed, int), SetControlVisibility(void *, int),
    SetStoreShelfButtons(CenterScene *, int);
/* The size of the window and of its text in tiles, the frame, the message,
 * the first tile, where the text starts, the sounds. */
void ShowPromptSingleB(CenterScene *, SceneCallback onClose, SceneCallback onOpen),
    SetPromptLayout(CenterScene *, int x, int y, int width, int height, int textX, int textY,
                    int textWidth, int textHeight, void *frame, int message, int firstTile, int,
                    int, int, int openSound, int closeSound);
}

/* "Details" on the theme shelf: opens a window with the theme's text and
 * dates (ShowThemeDetails draws it once it is open). */
extern "C" void PressThemeDetails(CenterScene *scene, MenuSprite *button) {
    SceneCallback onClose, onOpen;
    HighlightControl(scene, button, 1, 1);
    SetPromptLayout(scene, 1, 7, 30, 16, 0, 0, 0, 0, &scene->baseWindow1, 0, 256, 4, 0, 2,
                    MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND);
    onOpen = gCenterSteps[CENTER_STEP_SHOW_THEME_DETAILS];
    onOpen.adjust -= SCENE_CALLBACK_ADJUST;
    onClose = gCenterSteps[CENTER_STEP_ENABLE_STORE_SHELF_BUTTONS];
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleB(scene, onClose, onOpen);
    SceneCallback confirm = gCenterSteps[CENTER_STEP_HIDE_THEME_DETAILS];
    confirm.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.confirmFirst = confirm;
    SetControlVisibility(&scene->sortRowList, 0);
    SetStoreShelfButtons(scene, 0);
}
