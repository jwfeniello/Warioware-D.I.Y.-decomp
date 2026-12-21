#include "generated/prompt_positions.h"
#include "wwdiy/microgame_maker.h"

extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
extern u8 *gSaveWriteRecord; /* the game being edited */
int HasExtendedRuleTime(u8 *game);
void SetControlVisibility(void *control, int visible), RestoreMakerPanels(MicrogameMaker *),
    FillTilemapRange(BgLayer *, int tile);
}

/* "Any AI trigger times from 9-1 to 16-4 have been changed to "end"!" */
#define MSG_TIMES_CUT 0xA0006
#define PROMPT_TEXT_TILE 0x260
/* The second table entry of CallShowCreationModePanelB, a copy of
 * MAKER_CB_RESTORE_PANELS. */
#define MAKER_CB_RESTORE_PANELS_B 118
/* The length byte, reached from its rules' end (the offset is split as in
 * the retail code). */
#define LENGTH_BASE 0xDB89
#define LENGTH_FIELD (MAKER_GAME_LENGTH - LENGTH_BASE)

/* MAKER_CB_STORE_LENGTH: the length picker has closed with OK. Stores the
 * length picked in the game and shows the panels again. When a long game
 * becomes short and its AI uses times past the new end, the message that
 * they were changed to "end" comes first. */
extern "C" void StoreMakerGameLength(MicrogameMaker *scene) {
    u8 **owner = &gSaveWriteRecord;
    u8 *game = (*owner);
    MAKER_CONTROL(scene)->flags &= ~MAKER_LOCKED;
    u8 *base = game + LENGTH_BASE;
    if (scene->lengthChoice != MAKER_LENGTH_SHORT || !base[LENGTH_FIELD] ||
        !HasExtendedRuleTime(game))
        RestoreMakerPanels(scene);
    else {
        SetControlVisibility(&scene->lengthPicker, 0);
        FillTilemapRange(gBgLayers, 0);
        SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles,
                         GetMessageString(gMessageBank, MSG_TIMES_CUT), PROMPT_TEXT_TILE, 0,
                         MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
        MemberCallbackRecord onClose = gMakerCallbacks[MAKER_CB_RESTORE_PANELS_B];
        onClose.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
        ShowPromptSingleA((u8 *)scene, onClose, gNoCallback);
    }
    (*owner)[MAKER_GAME_LENGTH] = scene->lengthChoice;
}
