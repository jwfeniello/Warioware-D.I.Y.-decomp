#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep203UnselectPartners target_022055f8
extern SceneCallback gStep203UnselectPartners;
void SelectControl();
void SetSignalShown();

/* Press handler of "Be the Host" in the partner search. */
void SelectHost(CenterScene *scene, void *row) {
    scene->isHost = 1;
    SetSignalShown(scene, 1, 0);
    SelectControl(scene, row, gStep203UnselectPartners);
}
