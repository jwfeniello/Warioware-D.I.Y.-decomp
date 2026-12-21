#include "generated/member_callback.h"
#include "wwdiy/microgame_maker.h"
#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef MemberCallbackRecord Callback;

extern "C" {
extern u8 gSaveWorkBuffer[];  /* the other game (gMakerImportSource) */
extern u8 gSaveWorkBufferTitle[];  /* its title: gSaveWorkBuffer + MAKER_TITLE_TEXT */
extern u8 gMessageBank[];
extern Callback gMakerCallbacks[], gNoCallback;
void FillTilemapRange(BgLayer *, int tile), SetControlVisibility(void *, int visible),
    InitTextStringBuffer(MessageText *), SetMessageArg(MessageText *, int marker, u8 *text),
    ExpandTextMarkers(MessageText *, u8 *message), FreeTextStringBuffer(MessageText *),
    /* (scene, frame, text, first text tile, background, opening and closing
     * sounds, padding) */
    SizePromptToText(MicrogameMaker *, MakerTilemap *, u8 *, int, int, int, short, int),
    /* (scene, control, onFirst, onSecond, onOpen, confirmFirst, confirmOther) */
    ShowPromptChoice2(MicrogameMaker *, int, Callback, Callback, Callback, Callback, Callback),
    SetHelpText(SceneHelpText *, u8 *);
u8 *GetMessageString(u8 *, int message);
}

#define PROMPT_TEXT_TILE 608
#define MARKER_GAME 11                  /* {11} in MAKER_MSG_IMPORT_BACKGROUND */
/* "This background will be imported as your current game's background." */
#define MSG_HELP_IMPORT_BACKGROUND 0xB0003

/* Asks "Import the background from <game>?" over the other game's
 * background: hides the hub's panels, locks the game buttons and shows the
 * matching help text. Yes runs MAKER_CB_IMPORT_BACKGROUND, no
 * MAKER_CB_IMPORT_TO_SOURCE_B (back to choosing a game). */
extern "C" void AskImportMakerBackground(MicrogameMaker *scene) {
    FillTilemapRange(gBgLayers, 0);
    SetControlVisibility(&scene->tabGroup, 0);
    SetControlVisibility(&scene->artList, 0);
    SetControlVisibility(&scene->infoList, 0);
    SetControlVisibility(&scene->lengthPicker, 0);
    SetControlVisibility(&scene->gameButtonList, 0);
    SetControlVisibility(&scene->newPartPanel, 0);
    SetControlVisibility(&scene->partPanel, 0);
    SetControlVisibility(&scene->objectPanel, 0);
    scene->gameButtonList.flags |= MAKER_LOCKED;
    MessageText text;
    InitTextStringBuffer(&text);
    gSaveWorkBuffer[MAKER_TITLE_END] = 0;
    SetMessageArg(&text, MARKER_GAME, gSaveWorkBufferTitle);
    ExpandTextMarkers(&text, GetMessageString(gMessageBank, MAKER_MSG_IMPORT_BACKGROUND));
    SizePromptToText(scene, &scene->promptTiles, text.text, PROMPT_TEXT_TILE, 1,
                     MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
    Callback onFirst;
    Callback onSecond;
    onSecond = gMakerCallbacks[MAKER_CB_IMPORT_TO_SOURCE_B];
    onSecond.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    /* Member by member, unlike onSecond: so does the retail code. */
    onFirst.encodedThisAdjustment =
        gMakerCallbacks[MAKER_CB_IMPORT_BACKGROUND].encodedThisAdjustment - SCENE_CALLBACK_ADJUST;
    onFirst.functionAddress = gMakerCallbacks[MAKER_CB_IMPORT_BACKGROUND].functionAddress;
    ShowPromptChoice2(scene, 0, onFirst, onSecond, gNoCallback, gNoCallback, gNoCallback);
    SetHelpText(MAKER_HELP_BAR(scene), GetMessageString(gMessageBank, MSG_HELP_IMPORT_BACKGROUND));
    FreeTextStringBuffer(&text);
}
