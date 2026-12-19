/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeCenterScene ov005_021e1004_usa_indexed_structs
#define SetPage target_021fbcd8_a2485581291
#define LoadStoreGraphics target_021ef884
#define LoadCatalog target_02202a90
#define gNoCallback target_020bfc00
#define LoadCenterScreen target_021e1134
#define OpenWfcMenuAfterSettings target_021ea204
#define StartCenterFadeIn target_02202800
#define gCenterStepOpenTransferRecordDialog target_022057b8
#define gCenterStepOpenTransferPairPrompt target_02206238
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern int gCenterEntry;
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
