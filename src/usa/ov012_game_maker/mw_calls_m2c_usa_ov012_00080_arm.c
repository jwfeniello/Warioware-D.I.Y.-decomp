/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShipScreenForGame ov012_021e6fc8_usa_m2c
#define CloseMicrogameMaker ov012_021e6b58_usa_m2c
#define LoadEditorTextFieldTilemap ov012_021e7ae0_usa_m2c
#define DrawSelectedObjectName_021e7484 ov012_021e7484_usa_m2c
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define ReplaceSceneMode target_02002288
#define ReturnToPreviousScene target_020022b0
#define str_Menu_GTH target_021ef1d0
#define SetRomDirectory target_0200136c
#define FillTilemapRange target_02008e20
#define ClearGame target_0202e7c0
#define DrawSpriteText_020376c4 target_020376c4
#define gMessageBank target_021a2760
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
#define str_GTHName0_NSCR target_021ef368
#define str_GTHOrder_NSCR target_021ef378
#define str_GTHName1_NSCR target_021ef388
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
#define GetMessageString target_0200c3cc
#define GetObjectName target_02030f94
/* NAMES END */
typedef int s32;
typedef short s16;
typedef signed char s8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

s32 SetRomDirectory();
s32 ReplaceSceneMode();
s32 ReturnToPreviousScene();
s32 FillTilemapRange();
s32 LoadScreenTilemap();
s32 ClearGame();
s32 DrawSpriteText_020376c4();
/* data_0219f010: a main-binary state block; its byte 0xD3 is 1 while the
 * song preview plays (StartSongPreview) and cleared on leaving. */
extern s32 target_0219f010;
#define STATE_PREVIEW_PLAYING 0xD3
/* gBgLayers[3], main BG3: the code links its address as a symbol of its own. */
extern BgLayer target_021a0b0c;
extern s32 gMessageBank;
extern s32 gSaveWorkBuffer; /* gSaveManager.workBuffers[0] (wwdiy/save.h) */
extern SaveManagerHigh gSaveManagerHigh;
/* The text field backgrounds of the object name, the command and the info
 * text, loaded with the resources at str_Menu_GTH. */
extern s32 str_Menu_GTH;
extern s32 str_GTHName0_NSCR;
extern s32 str_GTHOrder_NSCR;
extern s32 str_GTHName1_NSCR;
extern s32 gShipKind;
extern s32 gMakerObject;
extern s32 gShipPlaced;
extern s32 gMakerArtItem;
extern s8 gShipShowIntro;
s32 GetMessageString();
s32 GetObjectName();

/* The name shown for an object without one. */
#define MSG_UNNAMED_OBJECT 0x24
#define OBJECT_NAME_LABEL 1        /* objectNameWidgets[1] */

/* Asks the scene manager for scene 0x1C (ReplaceSceneMode on the
 * manager; ResumeMicrogameMaker keeps the session when it comes back
 * from there) and clears data_021a2c90 and data_021a2ca0. */
void OpenShipScreenForGame(MicrogameMaker *scene) {
    ReplaceSceneMode(scene->base.manager, 0x1C);
    gShipKind = 0;
    gShipPlaced = 0;
    gShipShowIntro = 1;
    ((s8 *)&target_0219f010)[STATE_PREVIEW_PLAYING] = 0;
}

/* Leaves the scene (ReturnToPreviousScene) and resets the work copy in
 * workBuffers[0]. */
void CloseMicrogameMaker(MicrogameMaker *scene) {
    ReturnToPreviousScene(scene->base.manager);
    ((s8 *)&target_0219f010)[STATE_PREVIEW_PLAYING] = 0;
    ClearGame(&gSaveWorkBuffer);
}

/* Loads the background of the text field of the tab shown into main BG0
 * and clears main BG3. */
void LoadEditorTextFieldTilemap(MicrogameMaker *scene) {
    s16 tab;

    SetRomDirectory(&str_Menu_GTH);
    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        LoadScreenTilemap(&gBgLayers, &str_GTHName0_NSCR, 0, 0);
        break;
    case MAKER_TAB_ASSEMBLY:
        LoadScreenTilemap(&gBgLayers, &str_GTHOrder_NSCR, 0, 0);
        break;
    case MAKER_TAB_INFO:
        LoadScreenTilemap(&gBgLayers, &str_GTHName1_NSCR, 0, 0);
        break;
    }
    FillTilemapRange(&target_021a0b0c, 0);
}

/* For an object, draws its name (or the placeholder message) into the
 * object name label. */
void DrawSelectedObjectName_021e7484(MicrogameMaker *scene) {
    s32 name;

    if (gMakerArtItem == MAKER_ART_BACKGROUND) {
        return;
    }
    name = GetObjectName(gSaveManagerHigh.writeRecord, gMakerObject);
    if (name == 0) {
        name = GetMessageString(&gMessageBank, MSG_UNNAMED_OBJECT);
    }
    DrawSpriteText_020376c4(&scene->objectNameWidgets[OBJECT_NAME_LABEL], name, 0xE);
}
