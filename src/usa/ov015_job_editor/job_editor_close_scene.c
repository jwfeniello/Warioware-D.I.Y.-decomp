#include "wwdiy/job_editor.h"

/* Scene manager calls (main). */
void ReplaceSceneMode(void *manager, int mode);
void RequestSceneMode(void *manager, int mode);
void ReturnToPreviousScene(void *manager);
/* Declared without parameters, see CallReleaseJobEditorResources. */
void target_021dfa90();
extern int gShipKind;
extern int gShipPlaced;
extern signed char gShipShowIntro;

/* JOB_CB_SHIPPED, run when the screen has faded out after "Ship it?":
 * passes JOB_MODE_28 to the scene manager and resets three globals
 * (meaning unknown). */
void LeaveShippedJob(JobEditor *editor) {
    ReplaceSceneMode(editor->base.manager, JOB_MODE_28);
    gShipKind = 0;
    gShipPlaced = 0;
    gShipShowIntro = 1;
}

/* JOB_CB_CLOSE, run when the screen has faded out to leave: probably
 * returns to the previous scene. */
void CloseJobEditor(JobEditor *editor) {
    ReturnToPreviousScene(editor->base.manager);
}

/* JOB_CB_OPEN_WIDGET_SCENE (the script panel's onOpenScene): requests the
 * scene mode given by the pressed widget's id. */
void RequestSceneOfWidget(JobEditor *editor, SceneSprite *widget) {
    RequestSceneMode(editor->base.manager, widget->id);
}

/* Releases the screen's resources (ReleaseJobEditorResources); the
 * editor arrives in r0 and is passed on as it is. */
void ov015_021dede4_usa_m2c(void) {
    target_021dfa90();
}
