/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndConnectionAfterLoss ov005_021e5b18_usa_context
#define EndConnection target_021e5c08
/* NAMES END */
#include "wwdiy/center_calls.h"
 EndConnection();

/* Link guard of the box choice: the partner is gone. */
void EndConnectionAfterLoss(CenterScene *scene) {
    scene->shelfActive = 1;
    EndConnection(scene);
}
