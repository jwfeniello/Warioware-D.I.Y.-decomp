/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestSceneMode target_02002298
#define CopyFromSaveDataBuffer target_0202b2ec
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define ReplaceSceneMode target_02002288
#define ReturnToPreviousScene target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define ClearBuffer3800_020320d0 target_020320d0
#define CancelPromptWindow target_020387d4
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

/* The shop's entry globals, as wwdiy/shop.h names them. */
#define gShopEntryMode target_021a2c60
#define gShopEntryBooth target_021a2b94
#define gShopFreshEntry target_020c0b55
/* The shop's entry mode, booth (the comic booth: SAVE_KIND_COMIC) and
 * message (data_021a2b98, 0x50008 + it) for an import. */
#define IMPORT_SHOP_ENTRY_MODE 2
#define IMPORT_SHOP_BOOTH 2
#define IMPORT_SHOP_MESSAGE 7
/* data_021a2c90: set to the kind shipped (2, a comic; the job editor
 * clears it) before the ship screen. */
#define SHIP_KIND_COMIC 2

void ReplaceSceneMode(void *manager, s32 mode);
void RequestSceneMode(void *manager, s32 mode);
void ReturnToPreviousScene(void *manager);
void CopyFromSaveDataBuffer(M2C_UNK *manager, M2C_UNK *buffer, s32 kind);
void CommitSaveWithWorkerSync(M2C_UNK *manager);
void ClearBuffer3800_020320d0(M2C_UNK *comic);
void CancelPromptWindow();
extern M2C_UNK target_0219f010;
extern M2C_UNK gSaveManager;
extern M2C_UNK gComicImportSource;
extern M2C_UNK gComicWork;
extern M2C_UNK gSaveManagerHigh;
extern s32 gShopEntryBooth;
extern s32 target_021a2b98;
extern s32 gEditLock;
extern s32 gShopEntryMode;
extern s32 gShipKind;
extern s32 gShipPlaced;
extern s8 gShipShowIntro;
extern s8 gShopFreshEntry;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;

/* After the View button's fade (COMIC_CB_VIEW, proposed ViewComic): opens
 * the comic player on the comic. */
void ov014_021e1798_usa_m2c(ComicHome *home) {
    RequestSceneMode(home->base.manager, COMIC_MODE_PLAYER);
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
}

/* After "Ship it?" and the fade (COMIC_CB_SHIP, proposed ShipComic): goes
 * to the ship screen with a comic, setting data_021a2c90, data_021a2ca0
 * and data_020c0b54 for it (meanings unknown). */
void ov014_021e17bc_usa_m2c(ComicHome *home) {
    ReplaceSceneMode(home->base.manager, COMIC_MODE_SHIP);
    gShipKind = SHIP_KIND_COMIC;
    gShipPlaced = 0;
    gShipShowIntro = 1;
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
}

/* After the Import button's fade (COMIC_CB_OPEN_IMPORT_SHOP, proposed
 * OpenImportShop): opens the shop on the comic booth, from its default
 * place, to choose the comic to import from. */
void ov014_021e1694_usa_m2c(ComicHome *home) {
    RequestSceneMode(home->base.manager, COMIC_MODE_SHOP);
    gShopEntryBooth = IMPORT_SHOP_BOOTH;
    target_021a2b98 = IMPORT_SHOP_MESSAGE;
    gShopEntryMode = IMPORT_SHOP_ENTRY_MODE;
    gShopFreshEntry = 1;
    target_021a2b67 = 0;
    target_020c0b56 = 0;
    target_021a2b68 = 0;
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
}

/* Whether the title can't be changed (proposed IsComicTitleLocked): never
 * while nothing is locked, always while read-only, otherwise when the shown
 * comic's titleLocked byte is set. */
s32 ov014_021e2648_usa_m2c(void) {
    if (gEditLock == COMIC_EDIT_FREE) {
        return 0;
    }
    if (gEditLock == COMIC_EDIT_READ_ONLY) {
        return 1;
    }
    if ((*(ComicData **)((u8 *)&gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD))->titleLocked != 0) {
        return 1;
    }
    return 0;
}

/* The import picker's other-comic button, after the fade
 * (COMIC_CB_CHOOSE_OTHER_COMIC, proposed ReturnToImportShop): opens the
 * shop again as ov014_021e1694_usa_m2c does, but where it was left
 * (gShopFreshEntry 0). */
void ov014_021e1718_usa_m2c(ComicHome *home) {
    RequestSceneMode(home->base.manager, COMIC_MODE_SHOP);
    gShopEntryBooth = IMPORT_SHOP_BOOTH;
    target_021a2b98 = IMPORT_SHOP_MESSAGE;
    gShopEntryMode = IMPORT_SHOP_ENTRY_MODE;
    gShopFreshEntry = 0;
    target_021a2b67 = 0;
    target_020c0b56 = 0;
    target_021a2b68 = 0;
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
}

/* The saving window's `done` (COMIC_CB_SAVED, proposed FinishComicSave):
 * closes the prompt and copies the comic into the save manager's kind 2
 * data (CopyFromSaveDataBuffer; probably what makes it count as saved). */
void ov014_021e14cc_usa_m2c(void) {
    CancelPromptWindow();
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
    CopyFromSaveDataBuffer(&gSaveManager, &gComicWork, 2 /* SAVE_KIND_COMIC */);
}

/* After the fade out on leaving (COMIC_CB_CLOSE, proposed CloseComicHome):
 * returns to the screen below, clears the import buffer and writes the
 * save if it changed. */
void ov014_021e15a8_usa_m2c(ComicHome *home) {
    ReturnToPreviousScene(home->base.manager);
    ClearBuffer3800_020320d0(&gComicImportSource);
    if (*((u8 *)&gSaveManagerHigh + SAVE_HIGH_SAVE_NEEDED) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&gSaveManager);
}
