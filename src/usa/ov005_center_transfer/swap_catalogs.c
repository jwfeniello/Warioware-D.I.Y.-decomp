#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSwapRecordCatalogs gCenterSteps2[31]  /* 021e546c */
#define kSwapComicCatalogs gCenterSteps2[30]  /* 021e54cc */
#define kFinishCatalogSwap gCenterSteps2[29]  /* 021e5530 */

/* Steps while "Exchanging catalogs... Please wait." is shown: the two DS
 * systems send each other the headers of everything on their shelves, one
 * kind after the other. */

void SwapGameCatalogs(CenterScene *scene) {
    if (IsWindowOpen(scene) != 0) {
        scene->requestStep = kSwapRecordCatalogs;
        ExchangeCatalogs(scene, SAVE_KIND_GAME, 1, 1, 1);
    }
}

/* Step: the games' catalog has come; swaps the records'. */
void SwapRecordCatalogs(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) != 0) {
        scene->requestStep = kSwapComicCatalogs;
        ExchangeCatalogs(scene, SAVE_KIND_RECORD, 1, 1, 1);
    }
}

/* Step: the records' catalog has come; swaps the comics'. */
void SwapComicCatalogs(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) != 0) {
        scene->requestStep = kFinishCatalogSwap;
        ExchangeCatalogs(scene, SAVE_KIND_COMIC, 1, 1, 1);
    }
}
