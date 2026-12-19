/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShelfOk ov005_021fa0cc_usa_ShowTransferStatePrompt
#define gNoCallback target_020bfc00
#define StartStockProduct target_021fa2b8
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define IsShelfEntryInExtraSlot target_02040060
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
#define HasShelfExtraItem target_02040038
#define IsInWarehouse target_021fa288
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* Medal 105, seen from the shelf's save record. */
#define MEDAL_OFFSET (0x2c31 + 105)
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
int IsShelfEntryInExtraSlot(Shelf *), HasShelfExtraItem(Shelf *);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *);
void ShowPromptChoice2(CenterScene *, int, SceneCallback first, SceneCallback second,
                       SceneCallback, SceneCallback, SceneCallback);
int IsInWarehouse(CenterScene *);
void StartStockProduct(CenterScene *);
}

/* OK on the shelf page while a received product is put away. If the product
 * (or another one swapped for it) is still in the hand, "The product in the
 * hand will be deleted. Is this OK?" is asked; yes goes on. `accepted` tells
 * the sender whether the product was kept. Keeping one in the Warehouse gives
 * medal 105. */
extern "C" void PressShelfOk(CenterScene *scene) {
  scene->accepted = 1;
  if (!IsShelfEntryInExtraSlot(&scene->shelf) && IsInWarehouse(scene)) {
    unsigned char *record = (unsigned char *)scene->shelf.record;
    if (!record[MEDAL_OFFSET])
      record[MEDAL_OFFSET] = 1;
  }
  if (IsShelfEntryInExtraSlot(&scene->shelf)) {
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4c)), &scene->control28610,
                    &scene->baseWindow2);
    SceneCallback onYes = gCenterSteps[291] /* StartStockProduct */;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, 0, onYes, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
    scene->accepted = 0;
  } else if (HasShelfExtraItem(&scene->shelf)) {
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4c)), &scene->control28610,
                    &scene->baseWindow2);
    SceneCallback onYes = gCenterSteps[290] /* StartStockProduct */;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, 0, onYes, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
  } else
    StartStockProduct(scene);
}
