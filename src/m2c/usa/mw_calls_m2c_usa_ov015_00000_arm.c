/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveShippedJob ov015_021e0ddc_usa_m2c
#define CloseJobEditor ov015_021e0d88_usa_m2c
#define RequestSceneOfWidget ov015_021e0d98_usa_m2c
#define ReplaceSceneMode target_02002288
#define RequestSceneMode target_02002298
#define ReturnToPreviousScene target_020022b0
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
/* NAMES END */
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
