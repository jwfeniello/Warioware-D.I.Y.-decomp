/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReplaceBoxChoiceByShelf ov005_021e6ce8_usa_global_vectors
#define gCenterStepShowExchangeShelf_2 target_02205f70
#define SetPage target_021fbcd8_a2485581291
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowExchangeShelf_2;
extern void SetPage(CenterScene *scene, SceneCallback page, int enter);
#define kShowExchangeShelf gCenterStepShowExchangeShelf_2  /* 021e5ddc */

/* The exchange shelf replaces the box choice when the partner's product or
 * request came there; the shelf's contents are shown by the caller.
 * choosingBox stays set, so that the end of the exchange leads back. */
void ReplaceBoxChoiceByShelf(CenterScene *scene) {
    if (scene->choosingBox == 0) {
        return;
    }
    scene->keepShelf = 1;
    SetPage(scene, kShowExchangeShelf, 1);
    scene->choosingBox = 1;
}
