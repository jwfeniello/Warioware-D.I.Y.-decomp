/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStageMenu ov002_021e907c_usa_OpenRecordTileMenu
#define SetControlVisibility target_0200ea20
#define SeekControlAnimationToEnd target_0200e360
#define SetEntryAnimation target_02011960
#define IsStageItemRowObtained target_021e9774
#define GetItemStatus target_0202a48c
#define SetMenuPanelControlsVisibility target_021e751c
#define SetMenuSecondaryActionButtons target_021e9fe4
#define FinishListAnimations target_021ea6d4
#define GetSaveRecordTableEntry target_0202a41c
#define SelectStage target_021e9494
#define IsTutorialScriptDone target_02034e88
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
#define RestartControlAnimation target_0200f274
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

extern "C" {
void SetMenuPanelControlsVisibility(ShopScene *);
void SetMenuSecondaryActionButtons(ShopScene *, int, int, MemberCallbackRecord);
void FinishListAnimations(ShopScene *, SceneList *);
void SetControlVisibility(void *, int);
int IsStageItemRowObtained(ShopScene *, int);
void SetEntryAnimation(MenuSprite *, int, int);
int GetSaveRecordTableEntry(SaveRecord *, int, int);
void SelectStage(ShopScene *, int);
void SeekControlAnimationToEnd(MenuSprite *);
int IsTutorialScriptDone(u8 *);
void *GetMessageString(u8 *, u32);
void SetMessageWindowText(u8 *, void *);
int GetItemStatus(SaveRecord *, int, int);
void RestartControlAnimation(SceneList *, int);

extern MemberCallbackRecord gNoCallback;
extern SaveRecord gSaveManager;
extern u8 gTutorialScript[];
extern u8 gMessageBank[];
extern u8 gShopSteps[];
}

/* Entry 0 of gShopSteps is not a callback but two score thresholds:
 * {15, 30}. */
#define STAGE_18_SCORE (*(s32 *)(gShopSteps + 0))  /* 15 */
#define STAGE_6_SCORE (*(s32 *)(gShopSteps + 4))   /* 30 */

/* stageAvailable[i] (0x2DC54) as a byte address: the member form
 * compiles differently. */
#define AVAILABLE(i) (((u8 *)self + (i))[0x2dc54])

struct CallbackWords { s32 v[2]; };
/* flags2 bit 3 (SHOP_FLAG2_LAST_STAGES), and bit 3 (visible) of a
 * sprite's flags, as a bit field. */
struct Bit3 { u8 lo : 3; u8 f : 1; u8 hi : 4; };

/* Opens the stage menu of the game booth (view 7): secondary action buttons
 * set 7, the stage list shown, and each stage tile set from the save:
 * stages 0-8 and 18-21 by SaveRecord.menuEntryState (the state is the
 * animation, probably 0 locked, 1 new, 2 open; a state-2 stage whose IsStageItemRowObtained is 0 shows
 * 1), with the mark shown for state 1. Stages 9-13 (D.I.Y. 1-5 Shuffle) are
 * available when the player has a game in the matching row of 18 slots,
 * and 14-17 (D.I.Y. Mix) when any of them is. The marks of hidden tiles
 * 18-21 are hidden. Then it selects stage `stage`, shows "Wanna play some
 * games? Select a stage!" (0x50034) once the tutorial script is done, and
 * looks for a stage to unlock (announcedStage): 5 ("Diamond Software:
 * Shuffle") when every built-in game is obtained (status 1 or 2), 6
 * ("Diamond Software: Ultra Hard!") when stage 5's best score reaches 30,
 * 18 ("Mix All: Shuffle", with 19-21) when stages 18-21 do not exist yet
 * and stage 6's best score reaches 15.
 * With one, the scene control runs HighlightSelectedMenuMode (step 27)
 * after 16 frames and is locked meanwhile. */
extern "C" void OpenStageMenu(ShopScene *self, int stage)
{
    int i;
    SaveRecord *save = &gSaveManager;

    u8 any;

    SetMenuPanelControlsVisibility(self);
    SetMenuSecondaryActionButtons(self, 1, 7, gNoCallback);
    FinishListAnimations(self, &self->actionList);
    SetControlVisibility(&self->stageList, 1);
    any = 0;

    for (i = 0; i < SHOP_STAGES; i++) {
        u8 state = save->menuEntryState[i];
        int forced;
        AVAILABLE(i) = state >= 1;
        forced = state == 2;
        if (forced)
            forced = IsStageItemRowObtained(self, i) == 0;
        SetEntryAnimation(&self->stageTiles[i], forced ? 1 : state, 0);
        SetControlVisibility(&self->stageMarks[i], state == 1);
    }

    for (i = SHOP_STAGE_ROWS_FIRST; i <= SHOP_STAGE_ROWS_LAST; i++) {
        /* &AVAILABLE(i): (u8 *)self + i + 0x2dc54 compiles differently. */
        u8 *available = &AVAILABLE(i);
        int j;
        AVAILABLE(i) = 0;

        for (j = 0; j < SAVE_ITEM_ROW; j++) {
            if (GetSaveRecordTableEntry(save, SAVE_KIND_GAME, j + (i - SHOP_STAGE_ROWS_FIRST) * SAVE_ITEM_ROW) != 0) {
                *available = 1;
                any = 1;
                break;
            }
        }
        SetEntryAnimation(&self->stageTiles[i], *available ? 2 : 1, 0);
        SetControlVisibility(&self->stageMarks[i], 0);
    }

    for (i = SHOP_STAGE_ROWS_LAST + 1; i <= SHOP_STAGE_SPECIAL_LAST; i++) {
        AVAILABLE(i) = any;
        SetEntryAnimation(&self->stageTiles[i], any ? 2 : 1, 0);
        SetControlVisibility(&self->stageMarks[i], 0);
    }

    for (i = SHOP_STAGE_LAST_FIRST; i <= SHOP_STAGES - 1; i++) {
        if (((Bit3 *)&self->stageTiles[i].flags)->f == 0)
            SetControlVisibility(&self->stageMarks[i], 0);
    }

    SelectStage(self, stage);
    SeekControlAnimationToEnd(&self->stageTiles[SHOP_STAGE_CURSOR]);
    SeekControlAnimationToEnd(&self->secondaryActionButtons[1]);
    SeekControlAnimationToEnd(&self->secondaryActionButtons[2]);
    SeekControlAnimationToEnd(&self->secondaryActionButtons[3]);

    if (IsTutorialScriptDone(gTutorialScript)) {
        void *text = GetMessageString(gMessageBank, SHOP_MSG_SELECT_STAGE);
        SetMessageWindowText(self->base.messageWindow, text);
    }

    self->announcedStage = 0;
    if (save->menuEntryState[5] == 0) {
        int all = 1;
        for (i = 0; i < SAVE_ITEMS; i++) {
            if (GetItemStatus(save, SAVE_KIND_GAME, i) == ITEM_NONE || GetItemStatus(save, SAVE_KIND_GAME, i) == ITEM_DONE) {
                all = 0;
                break;
            }
        }
        if (all)
            self->announcedStage = 5;
    } else if (save->menuEntryState[6] == 0) {
        if (save->menuEntryScores[5][0] >= STAGE_6_SCORE)
            self->announcedStage = 6;
    } else if (((Bit3 *)&self->flags2)->f == 0 && ((Bit3 *)&self->flags2)->f == 0) {
        /* The test is made twice in the retail code. */
        if (save->menuEntryScores[6][0] >= STAGE_18_SCORE)
            self->announcedStage = SHOP_STAGE_LAST_FIRST;
    }

    if (self->announcedStage != 0) {
        RestartControlAnimation(&self->base.control, 0x10);
        /* gShopSteps[SHOP_STEP_HIGHLIGHT_MODE] with the stored adjustment. */
        CallbackWords callback;
        callback.v[0] = *(s32 *)(gShopSteps + SHOP_STEP_HIGHLIGHT_MODE * 8);
        callback.v[1] = *(s32 *)(gShopSteps + SHOP_STEP_HIGHLIGHT_MODE * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&self->base.control.done = callback;
        self->base.control.flags |= SCENE_CONTROL_LOCKED;
    }
}
