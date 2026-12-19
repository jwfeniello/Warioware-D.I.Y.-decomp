/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepEventScript main_0204e800_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HideEventObjectEffect main_0204eacc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gTutorialScript target_021cc990
#define IsTutorialScriptDone target_02034e88
#define ReturnToPreviousScene target_020022b0
#define EndTutorialScript target_02046dc0
#define ChangeEventObject target_0204eee8
/* NAMES END */
#include "wwdiy/event_script.h"

/* Callbacks are copied as two words (assigning the union compiles to a call
 * in some files). */
typedef struct { unsigned int word[2]; } CallbackWords;
#define CLEAR_CALLBACK(callback) (*(CallbackWords *)&(callback) = *(const CallbackWords *)&gNoCallback)
extern int gNoCallback;
extern int gTutorialScript;
int IsTutorialScriptDone(void *);
void ReturnToPreviousScene(void *manager);
void EndTutorialScript(EventProc *);
void ChangeEventObject(void *scene, int object, unsigned int animation, unsigned int effect);

/* The tutorial stage's step while its script runs (EVENT_CB_STEP_SCRIPT):
 * once the script has ended, ends the processor's work and goes back to
 * the screen below. */
void StepEventScript(EventScene *scene) {
    if (IsTutorialScriptDone(&gTutorialScript) == 0) {
        return;
    }
    EndTutorialScript(&scene->script);
    ReturnToPreviousScene(scene->base.manager);
    CLEAR_CALLBACK(scene->base.control.step);
}

/* EVENT_CB_EFFECT_SHOWN: an object's effect has played to its end; hides
 * the effect again and leaves the object shown. `effect` is the effect's
 * sprite, its id the object. */
void HideEventObjectEffect(EventScene *scene, MenuSprite *effect) {
    CLEAR_CALLBACK(effect->done);
    ChangeEventObject(scene, (int)effect->id, 0U, 1U);
}
