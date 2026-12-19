/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowOrbulonOverlay ov024_021ef674_usa_m2c
#define SetControlVisibility target_0200ea20
#define ShowOrbulonHeight target_021ef05c
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

SetControlVisibility();
ShowOrbulonHeight();

/* Shows or hides what the broadcast writes on the top screen: "LIVE", the
 * height and its "m". The first call passes `visible` on in r1, where it
 * already is. */
void ShowOrbulonOverlay(OrbulonStage *stage, int visible) {
    int i;

    SetControlVisibility(&stage->live);
    SetControlVisibility(&stage->metres, visible);
    if (visible != 0) {
        ShowOrbulonHeight(stage);
        return;
    }
    for (i = 0; i < STAGE_SCORE_DIGITS; i++)
        SetControlVisibility(&stage->heightDigits[i], 0);
}
