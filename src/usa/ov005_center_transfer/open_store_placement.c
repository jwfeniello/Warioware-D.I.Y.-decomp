#include "wwdiy/center.h"
extern SceneCallback gCenterStepShowStorePlacement;
void ChangePageFromStore();

/* Behind the dark screen: opens the shelf to put the game from the store on
 * it. */
void OpenStorePlacement(CenterScene *scene) {
    ChangePageFromStore(scene, gCenterStepShowStorePlacement);
}
