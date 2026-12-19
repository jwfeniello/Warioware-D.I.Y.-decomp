/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunShelfPage ov005_021f9d50_usa_ConfigureTransferSelectionBindings
#define SetFooterButton target_0220185c
#define IsInStore target_021ea9f4
#define SetControlVisibility target_0200ea20
#define SetSignalShown target_02201bec
#define HideFooterButtons target_0220193c
#define SelectKindTab target_021fce78
#define SetTopScreen target_021fa5b0
#define ShowCase target_02201e48
#define ShowCaseTurnButton target_02201cac
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern int gCenterCrateKind;
int IsInStore(CenterScene *);
void SetSignalShown(CenterScene *, int shown, int wifi), HideFooterButtons(CenterScene *),
    SetFooterButton(CenterScene *, int button, int shown, int atOnce),
    SelectKindTab(CenterScene *, int kind, int, int locked),
    target_021fcbf4(CenterScene *, int stocking, int own, int kind, int slot), /* OpenShelf */
    SetControlVisibility(void *, int),
    SetTopScreen(CenterScene *, int), ShowCase(CenterScene *, int, int, int),
    ShowCaseTurnButton(CenterScene *, int, int);
}

/* The shelf page, shared by the pages that use the player's own shelf; they
 * pass their show, first and prepare on. With `choosing` a product is picked
 * to be shipped to a Storage Crate ("What do you want to ship? Select it, then
 * tap OK!"); without, a received product waits in the extra slot and has to be
 * dragged to the shelf ("Decide where to stock this item..."). The callbacks:
 * after Back, after the product was stocked and saved, two run after a fade
 * from other code, and OK while choosing. */
extern "C" void RunShelfPage(
    CenterScene *scene, unsigned char choosing, unsigned char show, unsigned char first,
    unsigned char prepare, SceneCallback onBack, SceneCallback onStockedStep,
    SceneCallback then2570, SceneCallback then2578, SceneCallback onOk) {
  scene->onShelfBack = onBack;
  scene->onStocked = onStockedStep;
  scene->onPicked2 = then2570;
  scene->onPicked3 = then2578;
  scene->onShelfOk = onOk;
  if (!prepare) {
    int leaving = 0;
    if (!show && !first)
      leaving = 1;
    if (show) {
      SetSignalShown(scene, 1, scene->signalOfWifi);
      HideFooterButtons(scene);
      if (choosing) {
        int back = IsInStore(scene) ? CENTER_BUTTON_STORE_BACK : CENTER_BUTTON_BACK;
        scene->footerCallbacks[back] = gCenterSteps[111] /* PressShelfBack */;
        SetFooterButton(scene, back, 1, 1);
      }
      int ok = IsInStore(scene) ? CENTER_BUTTON_STORE_OK : CENTER_BUTTON_OK;
      SceneCallback onPress;
      if (!choosing)
        onPress = gCenterSteps[297] /* PressShelfOk */;
      else
        onPress = scene->onShelfOk;
      scene->footerCallbacks[ok] = onPress;
      SetFooterButton(scene, ok, 1, 1);
      int kind = gCenterCrateKind;
      scene->kindTab = kind;
      SelectKindTab(scene, kind, 0, 1);
      target_021fcbf4(scene, !choosing, 1, scene->kindTab, -1);
      if (choosing && scene->shelf.selected < 0) {
        SetFooterButton(scene, CENTER_BUTTON_STORE_OK, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
      }
      SetControlVisibility(&scene->boardList, 0);
      SetTopScreen(scene, CENTER_TOP_LAYOUT_HALL);
    }
    if (leaving) {
      SetControlVisibility(&scene->shelf, 0);
      ShowCase(scene, 0, 0, 0);
      ShowCaseTurnButton(scene, 0, 1);
    }
  }
}
