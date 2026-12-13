/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeSceneMode2 ov019_021e8250_usa_m2c
#define SetStageWidgetActive ov019_021e920c_usa_m2c
#define ChangeSceneMode1 ov019_021e809c_usa_m2c
#define ClampInt_021e93b8 ov019_021e93b8_usa_m2c
#define CheckLessonObjectivesOnExit ov019_021e93d4_usa_m2c
#define SetStageWidgetInactive ov019_021e921c_usa_m2c
#define SetEditorPlaybackSpeedWidget target_021e9a38
#define RequestSceneMode target_02002298
#define IsEditedGameComplete target_02206b60
#define ReturnToPreviousScene target_020022b0
#define gEditLock target_021a2c24
#define gCompanyDojoResult target_021a2b62
#define CheckEditorLessonObjectives target_02206ca4
/* NAMES END */
typedef int s32;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

 RequestSceneMode();
 ReturnToPreviousScene();
 SetEditorPlaybackSpeedWidget();
extern s32 gEditLock;   /* EDIT_SESSION_LESSON while a lesson runs */
extern s8 gCompanyDojoResult;
extern s8 target_021a2b70;
extern s8 target_021a2b72;
s32 IsEditedGameComplete();
s32 CheckEditorLessonObjectives();

/* Stores 2 in data_021a2b72 and asks the scene manager for scene mode 6. */
void ChangeSceneMode2(MicrogameEditor *editor) {
    target_021a2b72 = 2;
    RequestSceneMode(editor->sceneManager, 6);
}

/* SetEditorPlaybackSpeedWidget(editor, 1). */
void SetStageWidgetActive(MicrogameEditor *editor) {
    SetEditorPlaybackSpeedWidget(editor, 1);
}

/* Stores 1 in data_021a2b72 and asks the scene manager for scene mode 6. */
void ChangeSceneMode1(MicrogameEditor *editor) {
    target_021a2b72 = 1;
    RequestSceneMode(editor->sceneManager, 6);
}

/* Clamps *value to [min, max]. */
void ClampInt_021e93b8(s32 *value, s32 min, s32 max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

/* Marks the scene dirty. In a lesson it also clears data_021a2b70 and, when
 * IsEditedGameComplete returns nonzero, stores in data_021a2b62 whether the
 * lesson's objectives are met. */
void CheckLessonObjectivesOnExit(MicrogameEditor *editor) {
    s8 objectivesMet;

    ReturnToPreviousScene(editor->sceneManager);
    if (gEditLock != EDIT_SESSION_LESSON) {
        return;
    }
    target_021a2b70 = 0;
    if (IsEditedGameComplete(editor) == 0) {
        return;
    }
    if (CheckEditorLessonObjectives(editor) != 0) {
        objectivesMet = 1;
    } else {
        objectivesMet = 0;
    }
    gCompanyDojoResult = objectivesMet;
}

/* SetEditorPlaybackSpeedWidget(editor, 0). */
void SetStageWidgetInactive(MicrogameEditor *editor) {
    SetEditorPlaybackSpeedWidget(editor, 0);
}
