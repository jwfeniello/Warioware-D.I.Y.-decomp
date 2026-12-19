/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StockProduct ov005_021fa304_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define SetCenterStep target_021fc004
#define SaveShelfThen target_021fc4c8
#define StockProduct_data_02205888 target_02205888
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep285FinishStockProduct StockProduct_data_02205888
extern SceneCallback gNoCallback;
extern SceneCallback gStep285FinishStockProduct;
extern int gCenterCrateKind;
int CanRunStep();
void SetCenterStep();
void SaveShelfThen();

/* Step after OK with a received product on the shelf: once nothing is being
 * loaded, saves the shelf and goes on with FinishStockProduct. */
void StockProduct(CenterScene *scene) {
    if ((CanRunStep() != 0) && (scene->saveIdle != 0)) {
        scene->root.flags = (unsigned char) (scene->root.flags & ~SCENE_CONTROL_LOCKED);
        SetCenterStep(scene, 0, gNoCallback);
        SaveShelfThen(scene, gCenterCrateKind, gStep285FinishStockProduct);
    }
}
