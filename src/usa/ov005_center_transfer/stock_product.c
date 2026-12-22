#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov005_center_transfer.h"

/* Entries of the callback table, by number. */
#define gStep285FinishStockProduct StockProduct_data_02205888
extern SceneCallback gNoCallback;
extern SceneCallback gStep285FinishStockProduct;
int CanRunStep();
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
