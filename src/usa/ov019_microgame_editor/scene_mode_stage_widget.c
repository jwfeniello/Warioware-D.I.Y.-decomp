typedef int s32;
typedef signed char s8;
#include "wwdiy/company.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_data.h"

 RequestSceneMode();
 ReturnToPreviousScene();
 SetEditorPlaybackSpeedWidget();
extern s8 target_021a2b70;
extern s8 gCompanyEntryMode;
s32 IsEditedGameComplete();
s32 CheckEditorLessonObjectives();

/* Goes to the company (scene mode 6), into its hint room. */
void GoToCompanyHintRoom(MicrogameEditor *editor) {
    gCompanyEntryMode = COMPANY_ENTRY_HINT;
    RequestSceneMode(editor->sceneManager, 6);
}

/* SetEditorPlaybackSpeedWidget(editor, 1). */
void SetStageWidgetActive(MicrogameEditor *editor) {
    SetEditorPlaybackSpeedWidget(editor, 1);
}

/* Goes to the company (scene mode 6), into its problem room. */
void GoToCompanyProblemRoom(MicrogameEditor *editor) {
    gCompanyEntryMode = COMPANY_ENTRY_PROBLEM;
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
