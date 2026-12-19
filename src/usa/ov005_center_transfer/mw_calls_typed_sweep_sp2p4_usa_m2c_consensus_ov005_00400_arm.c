/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStoreThemeNumber ov005_021f0d7c_usa_m2c_consensus_sweep_sp2p4_natural
#define ParseNumberText target_021dea28
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;
void ParseNumberText(char *);

/* The number of store theme `index` (0 or 1), from its file name. Declared
 * void, but the value ParseNumberText returns is the result. */
void GetStoreThemeNumber(CenterScene *scene, int index) {
    ParseNumberText((char *)((index * sizeof(CenterNdFile)) +
                                       (int)gCenterWork->store.themeFiles + CENTER_FILE_NUMBER));
}
