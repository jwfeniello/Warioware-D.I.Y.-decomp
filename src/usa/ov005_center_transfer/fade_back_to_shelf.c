#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepStartReturnToShelf;
#define kStartReturnToShelf gCenterStepStartReturnToShelf  /* 021e7a80 */
extern int FadeFromShelf();

/* A request was answered: fades, then shows the shelf (or the box choice)
 * that was open before. */
void FadeBackToShelf(CenterScene *scene) {
    FadeFromShelf(scene, kStartReturnToShelf);
    scene->requestStep = gNoCallback;
}
