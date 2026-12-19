/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetThemeGameCount ov005_021f0cb0_usa_m2c_consensus_sweep_sp2p4_natural_s
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;

/* Sets the number of games of a theme and starts its list over; a count the
 * list has no room for becomes 0. */
void SetThemeGameCount(CenterScene *scene, int theme, int count) {
    gCenterWork->store.themeLoaded[theme] = 0;
    if (count > CENTER_THEME_GAMES) {
        gCenterWork->store.themeItemCounts[theme] = 0;
        return;
    }
    gCenterWork->store.themeItemCounts[theme] = count;
}
