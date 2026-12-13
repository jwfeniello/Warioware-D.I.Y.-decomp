/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDeleteShelfItem ov002_021e3f44_usa_ShowShopRecordMessage
#define gNoCallback target_020bfc00
#define gSaveWorkBuffer target_021a5d24
#define gMessageBank target_021a2760
#define IsValidArchiveHeader target_0202da58
#define GetMessageString target_0200c3cc
#define RefreshShopButtons target_020402d4
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
extern int gShopKind;
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0], where
 * the chosen item is loaded. */
extern u8 gSaveWorkBuffer[];
extern u8 gMessageBank[];
int IsValidArchiveHeader(u8 *), GetMessageString(u8 *, int);
void RefreshShopButtons(Shelf *),
    ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    SizePromptToText(ShopScene *, BgLayer *, int, int, int, int, int, int),
    ShowPromptChoice2(ShopScene *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord);
}

/* Press callback of the delete button of a shelf item (steps 40, 89 and
 * 144): presses it, refreshes the shelf's buttons and asks "Is it OK to
 * delete this game?" (record, comic: + gShopKind), or "This game's data is
 * corrupted. Is it OK to delete?" when work buffer 0 does not hold a valid
 * creation. The window's first button runs SaveMenuAndClearTileCell
 * (SHOP_STEP_DELETE_ITEM). */
extern "C" void AskDeleteShelfItem(ShopScene *scene, int button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  int base = (u8 *)gSaveWorkBuffer != 0 && IsValidArchiveHeader(gSaveWorkBuffer)
                 ? SHOP_MSG_DELETE_ITEM
                 : SHOP_MSG_CORRUPTED;
  int kind = gShopKind;
  RefreshShopButtons(&scene->shelf);
  int message = GetMessageString(gMessageBank, kind + base);
  SizePromptToText(scene, &scene->windowTilemap2, message, 0x300, 1, MENU_PROMPT_OPEN_SOUND,
                   MENU_PROMPT_CLOSE_SOUND, 20);
  MemberCallbackRecord onFirst = gShopSteps[SHOP_STEP_DELETE_ITEM];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, onFirst, gNoCallback, gNoCallback, gNoCallback,
                                  gNoCallback);
}
