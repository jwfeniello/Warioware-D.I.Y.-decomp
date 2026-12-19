/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckCommandSent ov005_021ff718_usa_m2c
#define IsCommandOutIdle target_021e8a3c
/* NAMES END */
#include "wwdiy/center_exchange.h"
int IsCommandOutIdle();           /* the command handle is not under way */

/* Whether the last command has gone out; if it is still under way, the link
 * is marked as failed. */
int CheckCommandSent(CenterScene *scene) {
    if (IsCommandOutIdle(scene->link) == 0) {
        scene->linkFailed = 1;
        return 0;
    }
    return 1;
}
