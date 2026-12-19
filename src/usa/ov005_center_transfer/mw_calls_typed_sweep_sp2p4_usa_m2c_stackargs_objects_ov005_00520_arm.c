/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStorePlacement ov005_021f6774_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ChangePageFromStore target_021ef9ec
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterStepShowStorePlacement;
void ChangePageFromStore();

/* Behind the dark screen: opens the shelf to put the game from the store on
 * it. */
void OpenStorePlacement(CenterScene *scene) {
    ChangePageFromStore(scene, gCenterStepShowStorePlacement);
}
