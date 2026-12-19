/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectHost ov005_021fdadc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SelectControl target_02201b00
#define SetSignalShown target_02201bec
/* NAMES END */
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
