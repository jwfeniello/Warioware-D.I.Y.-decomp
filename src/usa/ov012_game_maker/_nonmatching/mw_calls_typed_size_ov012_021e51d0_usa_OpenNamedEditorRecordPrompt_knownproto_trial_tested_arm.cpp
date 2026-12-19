/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskImportMakerObject ov012_021e51d0_usa_OpenNamedEditorRecordPrompt_v0
#define gMakerCallbacks target_021ecd00
#define gSaveWorkBuffer target_021a5d24
#define SetControlVisibility target_0200ea20
#define SetMessageArg target_0200c250
#define gSaveWorkBufferTitle target_021a5d40
#define FillTilemapRange target_02008e20
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define FreeTextStringBuffer target_0200c05c
#define GetObjectName target_02030f94
#define OpenObjectFrameCopyPrompt_02038b48 target_02038b48
#define gBgLayers target_021a0ad0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/microgame_maker.h"

/* The text of a prompt with its markers filled in (MessageText in
 * wwdiy/widget.h). */
struct PromptText {
    int source, text;
    u8 args[68];
};

extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
extern u8 gSaveWorkBuffer[];  /* the other game (gMakerImportSource) */
extern u8 gSaveWorkBufferTitle[];  /* its title: gSaveWorkBuffer + MAKER_TITLE_TEXT */
void FillTilemapRange(BgLayer *, unsigned short tile), SetControlVisibility(void *, int visible),
    InitTextStringBuffer(PromptText *), SetMessageArg(PromptText *, int marker, u8 *text),
    ExpandTextMarkers(PromptText *, int message), FreeTextStringBuffer(PromptText *);
u8 *GetObjectName(u8 *game, int object);
/* Sets up a prompt of a fixed size, leaving room for the count window
 * above it. */
void OpenObjectFrameCopyPrompt_02038b48(u8 *scene, int text, u8 *tiles, int textTile);
}

#define PROMPT_TEXT_TILE 608
/* The markers of MAKER_MSG_IMPORT_OBJECT. */
#define MARKER_OBJECT 2
#define MARKER_GAME 11
/* 021e5764 ReturnToMakerImportPicker, which goes back a step. */
#define MAKER_CB_RETURN_TO_PICKER 97

/* Asks "Import <object> from <game>?" about the object chosen in the other
 * game's picker, with the art points it costs counted down above
 * (MAKER_CB_DRAW_IMPORT_COUNT, MAKER_CB_COUNT_IMPORT). Yes runs
 * MAKER_CB_IMPORT_OBJECT, no goes back to the picker. */
extern "C" void AskImportMakerObject(MicrogameMaker *scene) {
    MAKER_CONTROL(scene)->flags &= 127; /* not MAKER_LOCKED */
    FillTilemapRange(gBgLayers, 0);
    SetControlVisibility(&scene->importList, 0);
    SetControlVisibility(&scene->importAnimationList, 0);
    int object = scene->importWidgets[IMPORT_CURSOR].id;
    PromptText text;
    InitTextStringBuffer(&text);
    gSaveWorkBuffer[MAKER_TITLE_END] = 0;
    SetMessageArg(&text, MARKER_GAME, gSaveWorkBufferTitle);
    SetMessageArg(&text, MARKER_OBJECT, GetObjectName(gSaveWorkBuffer, object));
    ExpandTextMarkers(&text, GetMessageString(gMessageBank, MAKER_MSG_IMPORT_OBJECT));
    OpenObjectFrameCopyPrompt_02038b48((u8 *)scene, text.text, (u8 *)&scene->promptTiles,
                                       PROMPT_TEXT_TILE);
    MemberCallbackRecord confirmFirst, onFirst, onSecond, onOpen;
    onOpen = gMakerCallbacks[MAKER_CB_DRAW_IMPORT_COUNT];
    onOpen.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    confirmFirst = gMakerCallbacks[MAKER_CB_COUNT_IMPORT];
    confirmFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    onSecond = gMakerCallbacks[MAKER_CB_RETURN_TO_PICKER];
    onSecond.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    onFirst = gMakerCallbacks[MAKER_CB_IMPORT_OBJECT];
    onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)scene, 0, onFirst, onSecond, onOpen, confirmFirst, gNoCallback);
    FreeTextStringBuffer(&text);
}
