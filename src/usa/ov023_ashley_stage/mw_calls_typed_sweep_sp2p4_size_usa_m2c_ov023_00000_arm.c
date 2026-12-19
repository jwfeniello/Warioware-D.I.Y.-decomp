/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnCommand ov023_021ea234_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define ShowAshleySceneryStep target_021ed7c4
#define gScreens target_020c94f4
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

SetControlVisibility();
ShowAshleySceneryStep();

/* The command text comes: hides the stage's sprites and Ashley and starts
 * the television picture that opens to the microgame. */
void AshleyStage_OnCommand(AshleyStage *stage) {
    int i;

    for (i = 0; i < STAGE_SCORE_DIGITS; i++)
        SetControlVisibility(&stage->scoreDigits[i], 0);
    for (i = 0; i < STAGE_MAX_LIVES; i++)
        SetControlVisibility(&stage->books[i], 0);
    SetControlVisibility(&stage->red, 0);
    ShowAshleySceneryStep(stage, 0, gAshleyOpenScenery, ASHLEY_OPEN_STEPS);
    gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
}
