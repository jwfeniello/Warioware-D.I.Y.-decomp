/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShopScene ov002_021df79c_usa_shop_state
#define gSaveManager target_021a2d24
#define LoadViewBackgrounds target_021e69a8
#define SetViewDisplay target_021e66e0
#define FinishListAnimations target_021ea6d4
#define StartTutorialFile target_02034c58
#define gTutorialScript target_021cc990
#define gSaveManagerHigh target_021cad24
#define SetUpShopShelf target_021e72a0
#define LoadRackTilemap target_021e74ac
#define SetUpShelfView target_021e97e8
#define HasPendingNotice target_021e7700
#define SeekControlAnimationToEnd target_0200e360
#define SelectHomeOption target_021e7ba8
#define SetMenuEntryAnimationState target_021eb1ec
#define SetMenuMessageTextIfReady target_021eb284
#define SortMenuEntriesByScore target_021eb5e4
#define gNoCallback target_020bfc00
#define gKeyInput target_020c975c
#define gEditLock target_021a2c24
#define gSaveFlags target_021a5850
#define UpdateUnlockFlags target_02028c98
#define ApplyUnlockRewards target_020296a8
#define IsTutorialScriptDone target_02034e88
#define IsMenuRecordValid target_021eb548
#define UpdateDailyRecords target_021ebeec
#define GetRankingEntry target_021eb42c
#define ShowControlWithParams target_02012198
#define ResetTileRowAndPointer target_0202b428
#define CommitSaveWithWorkerSync target_0202c25c
#define CallInitializeScenePromptControls target_0203566c
#define SetUpShopScene target_021e0124
#define ShowHomeControls target_021e7668
#define SelectBoothOption target_021e7d4c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern SceneCallback gNoCallback;
extern M2C_UNK gKeyInput;
extern M2C_UNK target_021a4d24;
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gShopEntryBooth;
extern s32 target_021a2b98;  /* entry mode 2: message 0x50008 + it is shown */
extern s32 gShopBooth;
extern s32 gShopOption;
extern s32 gShopKind;
extern s32 gEditLock;
extern s32 gShopEntryMode;
extern s32 gShopShelfPage;
extern s32 gShopEntryTab;
extern s32 gShopSlot;
/* SaveRecord.flags of gSaveManager (gSaveManager + 0x2B2C), loaded as a
 * symbol of its own. */
extern s32 gSaveFlags;
extern M2C_UNK gSaveManager;
extern M2C_UNK gTutorialScript;  /* the tutorial script state (StartTutorialFile) */
extern u32 gShopView;
extern u8 gShopFreshEntry;
extern u8 target_021a2b67;
s32 UpdateUnlockFlags(void *);
s32 ApplyUnlockRewards(M2C_UNK *);
s32 IsTutorialScriptDone(void *);
s32 HasPendingNotice(ShopScene *);
s32 IsMenuRecordValid(void *, ShopRankEntry *);
s32 UpdateDailyRecords(void *);
ShopRankEntry *GetRankingEntry(void *, s32, s32, s32);
u32 SeekControlAnimationToEnd(void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ResetTileRowAndPointer(void *, s32);
void CommitSaveWithWorkerSync(void *);
void StartTutorialFile(void *, s32);
void CallInitializeScenePromptControls(void *);
void SetUpShopScene(ShopScene *);
void SetViewDisplay(void *, u32, s32, s32);
void LoadViewBackgrounds(void *, u32, s32, s32);
void SetUpShopShelf(ShopScene *, s32, u8, s32);
void LoadRackTilemap(ShopScene *, s32);
void ShowHomeControls(ShopScene *);
void SelectHomeOption(ShopScene *, s32, s32);
void SelectBoothOption(ShopScene *, s32, s32);
void SetUpShelfView(ShopScene *, s32, s32);
void FinishListAnimations(void *, void *);
void SetMenuEntryAnimationState(ShopScene *, s32, s32);
void SetMenuMessageTextIfReady(ShopScene *, s32);
void SortMenuEntriesByScore(void *, void *, s32);

/* Tutorials of the shop (StartTutorialFile), started on a fresh entry
 * while their bit of SaveRecord.flags (0x021a4d24 + 0xB2C = gSaveManager +
 * 0x2B2C) is clear. */
#define SHOP_TUTORIAL_FIRST 0x18

/* The shop's start (vtable slot 2). On a fresh entry (gShopFreshEntry) it
 * resets the shop globals and, in entry mode 0, starts the first unseen
 * shop tutorial. It sets the scene up, fades in, and enters the view that
 * fits gShopEntryMode:
 *
 *   1  the shelf of booth gShopEntryBooth (view 4, rack 2);
 *   2  on a fresh entry the booth gShopEntryBooth (view 2) or, with
 *      data_021a2b67 set, the open home (view 1); otherwise the shelf;
 *   0  on a fresh entry the daily records are updated, the unlocks
 *      applied and saved, and the home shown (view 0 when
 *      HasPendingNotice, else the open home); otherwise the shelf.
 *
 * Finally the scores are ranked unless that was done already. */
void StartShopScene(ShopScene *scene) {
    u8 fadeArg;
    s32 ranked;

    if (gShopFreshEntry != 0) {
        gShopKind = 0;
        gShopView = SHOP_VIEW_HOME_OPEN;
        gShopBooth = 0;
        gShopOption = 0;
        gShopShelfPage = 0;
        gShopSlot = 0;
        gShopEntryTab = 0;
        if (gShopEntryMode == 0) {
            if (!(M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x2000)) {
                StartTutorialFile(&gTutorialScript, SHOP_TUTORIAL_FIRST);
            } else if (!(M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x4000)) {
                StartTutorialFile(&gTutorialScript, SHOP_TUTORIAL_FIRST + 1);
            } else if (!(M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x8000)) {
                StartTutorialFile(&gTutorialScript, SHOP_TUTORIAL_FIRST + 2);
            }
        }
    }
    CallInitializeScenePromptControls(scene);
    SetUpShopScene(scene);
    fadeArg = 1;
    ShowControlWithParams(&scene->fade, 1, 0x10, 1, fadeArg);
    scene->fade.done = gNoCallback;
    ranked = 0;
    switch (gShopEntryMode) {
    case 1:
        ResetTileRowAndPointer(&gSaveManager, gShopEntryBooth);
        /* One block, as the matched code was compiled. */
        { gShopKind = gShopEntryBooth;
gShopOption = 0;
gShopBooth = gShopEntryBooth;
gShopView = SHOP_VIEW_SHELF; }
        LoadRackTilemap(scene, 2);
        SetViewDisplay(scene, gShopView, 1, 1);
        LoadViewBackgrounds(scene, gShopView, 1, 1);
        SetUpShopShelf(scene, 1, 1U, 0);
        SetUpShelfView(scene, 1, 1);
        FinishListAnimations(scene, &scene->secondaryActionList);
        SetMenuMessageTextIfReady(scene, gShopKind + 0x50031);
        if (gEditLock == 3) {
            M2C_FIELD(&gKeyInput, s8 *, 0x78) = 0;
        }
        break;
    case 2:
        if (gShopFreshEntry != 0) {
            gShopKind = gShopEntryBooth;
            gShopBooth = gShopEntryBooth;
            gShopOption = 0;
            if (target_021a2b67 == 0) {
                gShopView = SHOP_VIEW_BOOTH;
                scene->view = SHOP_VIEW_BOOTH;
                SetViewDisplay(scene, gShopView, 1, 1);
                LoadViewBackgrounds(scene, gShopView, 1, 1);
                SetMenuEntryAnimationState(scene, 1, 0);
                SelectBoothOption(scene, gShopOption, 1);
                FinishListAnimations(scene, &scene->actionList);
                SeekControlAnimationToEnd(&scene->slideSprites[0]);
            } else {
                gShopView = SHOP_VIEW_HOME_OPEN;
                SetViewDisplay(scene, 1U, 1, 1);
                LoadViewBackgrounds(scene, gShopView, 1, 1);
                SelectHomeOption(scene, 0, 1);
                FinishListAnimations(scene, &scene->pairList);
            }
        } else {
            gShopView = SHOP_VIEW_SHELF;
            LoadRackTilemap(scene, gShopOption);
            SetViewDisplay(scene, gShopView, 1, 1);
            LoadViewBackgrounds(scene, gShopView, 1, 1);
            SetMenuEntryAnimationState(scene, 1, 0);
            SetUpShopShelf(scene, 0, 0U, 0);
            SetUpShelfView(scene, 1, 1);
            FinishListAnimations(scene, &scene->secondaryActionList);
            SeekControlAnimationToEnd(&scene->slideSprites[0]);
        }
        SetMenuMessageTextIfReady(scene, target_021a2b98 + 0x50008);
        break;
    default:
    case 0:
        if (gShopFreshEntry != 0) {
            scene->flags = (scene->flags & ~SHOP_FLAG_DAILY_CHANGED) | (UpdateDailyRecords(scene) & 1);
            if (IsTutorialScriptDone(&gTutorialScript) != 0) {
                if (UpdateUnlockFlags(&gSaveManager) != 0) {
                    gSaveManagerHigh.dirty = 1U;
                }
                if (ApplyUnlockRewards((s32 *) &gSaveManager) != 0) {
                    /* SaveRecord.flags |= 0x80, then mark the save dirty;
                     * these statements are in the matched order. */
                    u32 *flags = (u32 *)&gSaveFlags;
u8 *slot = &gSaveManagerHigh.dirty;
u8 pending = 1;
*flags |= 0x80;
                    *slot = pending;
                }
                if (gSaveManagerHigh.dirty != 0) {
                    CommitSaveWithWorkerSync(&gSaveManager);
                }
                /* The shifts read bit 0 and write bit 1 of the flags; masks
                 * compile differently. */
                if (((u32) (scene->flags << 0x1F) >> 0x1F) != 0) {
                    ranked = 1;
                    SortMenuEntriesByScore(scene, NULL, 0);
                    scene->flags = (scene->flags & ~SHOP_FLAG_RANK_VALID) | ((u32) (IsMenuRecordValid(scene, GetRankingEntry(scene, 0, 0, 0)) << 0x1F) >> 0x1E);
                }
            } else {
                scene->flags &= ~SHOP_FLAG_DAILY_CHANGED;
            }
            if (HasPendingNotice(scene) != 0) {
                gShopView = SHOP_VIEW_HOME;
                SetViewDisplay(scene, 0U, 1, 1);
                LoadViewBackgrounds(scene, gShopView, 1, 1);
                ShowHomeControls(scene);
            } else {
                LoadViewBackgrounds(scene, gShopView, 1, 1);
                SelectHomeOption(scene, 0, 1);
                FinishListAnimations(scene, &scene->pairList);
            }
        } else {
            gShopView = SHOP_VIEW_SHELF;
            LoadRackTilemap(scene, gShopOption);
            SetViewDisplay(scene, gShopView, 1, 1);
            LoadViewBackgrounds(scene, gShopView, 1, 1);
            SetUpShopShelf(scene, 0, 0U, 0);
            SetUpShelfView(scene, 1, 1);
            FinishListAnimations(scene, &scene->secondaryActionList);
        }
        break;
    }
    scene->view = gShopView;
    if (ranked == 0) {
        SortMenuEntriesByScore(scene, NULL, 0);
    }
}
