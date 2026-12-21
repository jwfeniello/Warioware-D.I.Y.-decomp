#include "wwdiy/center_calls.h"
 EndConnection();

/* Link guard of the box choice: the partner is gone. */
void EndConnectionAfterLoss(CenterScene *scene) {
    scene->shelfActive = 1;
    EndConnection(scene);
}
