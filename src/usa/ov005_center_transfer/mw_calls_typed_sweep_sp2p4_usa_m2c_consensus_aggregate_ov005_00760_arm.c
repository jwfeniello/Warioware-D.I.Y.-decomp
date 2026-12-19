/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnCaseSlidOut ov005_02201fe0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
void SetControlVisibility(void *, int);

/* The case has slid out: hides it. */
void OnCaseSlidOut(CenterScene *scene) {
    SetControlVisibility(&scene->packageCase, 0);
    scene->packageCase.onScroll = gNoCallback;
}
