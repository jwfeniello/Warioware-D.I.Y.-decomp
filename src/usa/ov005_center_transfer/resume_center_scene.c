#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
extern SceneCallback gNoCallback;
void LoadCenterScreen(CenterScene *);
void OpenWfcMenuAfterSettings(CenterScene *);
void LoadStoreGraphics(void *scene, int show, int load);
void StartCenterFadeIn();
void LoadCatalog(void *scene, int kind, int copy);
/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepOpenTransferRecordDialog;
extern SceneCallback gCenterStepOpenTransferPairPrompt;
extern void SetPage(CenterScene *scene, SceneCallback page, int enter);
#define kOpenTransferRecordDialog gCenterStepOpenTransferRecordDialog  /* 021ef77c */
#define kOpenTransferPairPrompt gCenterStepOpenTransferPairPrompt  /* 021f6ccc */

/* CCenter's virtual slot 13: the player is back from trying a product or
 * from the connection settings. Builds the screen again and opens the page
 * that was left (gCenterEntry). */
void ResumeCenterScene(CenterScene *scene) {
    extern void SetPage();
    int kind;

    scene->unknown2550 = 1;
    LoadCenterScreen(scene);
    StartCenterFadeIn(scene, gNoCallback);
    switch (gCenterEntry) {
    case CENTER_ENTRY_WAREHOUSE:
        scene->connection = CENTER_CONNECTION_WFC;
        kind = 0;
        scene->wfcChoice = CENTER_WFC_WAREHOUSE;
        scene->inWarehouse = 1;
        do {
            LoadCatalog(scene, kind, 1);
            kind += 1;
        } while (kind < 3);
        SetPage(scene, kOpenTransferRecordDialog, 1);
        break;
    case CENTER_ENTRY_STORE:
        scene->connection = CENTER_CONNECTION_WFC;
        scene->wfcChoice = CENTER_WFC_STORE;
        scene->storeChoice = 0;
        int load = (int)(1);               /* kept in a register across the two calls */
        LoadCatalog(scene, 0, 1);
        LoadStoreGraphics(scene, 1, 1);
        LoadStoreGraphics(scene, 0, load);
        SetPage(scene, kOpenTransferPairPrompt, 1);
        break;
    case CENTER_ENTRY_WFC_SETTINGS:
        OpenWfcMenuAfterSettings(scene);
        break;
    }
    gCenterEntry = CENTER_ENTRY_START;
    scene->unknown2550 = 0;
}
