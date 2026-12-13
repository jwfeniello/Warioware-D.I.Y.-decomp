/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmObjectCopyTarget ov012_021e332c_usa_ConfirmEditorRecordSlot
#define gNoCallback target_020bfc00
#define GetFreeObjectTileCount target_0203135c
#define CountObjectArtBlocks target_02031188
#define IsObjectRuleSlotUsed target_02030a34
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
extern u8 *MAKER_GAME_SYMBOL;
int GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int),
    IsObjectRuleSlotUsed(u8 *, int, int);
}
/* Callback table entries: the two buttons of the "the object has rules"
 * prompt, and the copy panel's step. */
#define CALLBACK_RULES_FIRST 64
#define CALLBACK_RULES_SECOND 140
#define CALLBACK_COPY_STEP 138
#define PROMPT_TEXT_TILE 608

/* Copy panel confirm button: when the source object has rules (slot 0 in
 * use), asks with a two-button prompt (MAKER_MSG_COPY_HAS_RULES, probably
 * whether to copy them). Otherwise clears copyRules, locks input and
 * starts the copy panel's first widget (step CALLBACK_COPY_STEP from
 * timer 0). The capacity counts it reads are not used. */
extern "C" void ConfirmObjectCopyTarget(MicrogameMaker *scene, MakerWidget *widget) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)widget, 0, 1, 0);
  u8 **const model = &MAKER_GAME_SYMBOL;
  GetFreeObjectTileCount(*model);
  CountObjectArtBlocks(*model, scene->copySourceItem - 1);
  if (IsObjectRuleSlotUsed(*model, scene->copySourceItem - 1, 0)) {
    ActivateButtonAndPlaySound((u8 *)scene, (u8 *)widget, 0, 1, 0);
    int msg = GetMessageString(gMessageBank, MAKER_MSG_COPY_HAS_RULES);
    SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles, msg, PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
    MemberCallbackRecord confirm, cancel;
    cancel = gMakerCallbacks[CALLBACK_RULES_SECOND];
    cancel.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    confirm = gMakerCallbacks[CALLBACK_RULES_FIRST];
    confirm.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)scene, 0, confirm, cancel, gNoCallback, gNoCallback,
                    gNoCallback);
  } else {
    scene->copyRules = 0;
    scene->copyPanelWidgets[0].timer = 0;
    MemberCallbackRecord next = gMakerCallbacks[CALLBACK_COPY_STEP];
    next.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->copyPanelWidgets[0].step = next;
    scene->base.control.flags |= MAKER_LOCKED;
  }
}
