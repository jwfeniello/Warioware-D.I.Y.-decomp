/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneWithAnimationMode0 ov012_021e6fc8_usa_m2c
#define CloseSceneAndFlush ov012_021e6b58_usa_m2c
#define LoadEditorTextFieldTilemap ov012_021e7ae0_usa_m2c
#define DrawSelectedObjectName_021e7484 ov012_021e7484_usa_m2c
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define ReplaceSceneMode target_02002288
#define ReturnToPreviousScene target_020022b0
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define DrawSpriteText_020376c4 target_020376c4
#define gMessageBank target_021a2760
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
#define GetMessageString target_0200c3cc
#define GetObjectName target_02030f94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

 LoadTwoResources();
 ReplaceSceneMode();
 ReturnToPreviousScene();
 FillTilemapRange();
 LoadScreenTilemap();
 ClearAndInitRecord_0202e7c0();
 DrawSpriteText_020376c4();
/* data_0219f010: a main-binary state block; its byte 0xD3 is 1 while the
 * song preview plays (SetupPanelState_021e2bc4) and cleared on leaving. */
extern M2C_UNK target_0219f010;
#define STATE_PREVIEW_PLAYING 0xD3
/* gBgLayers[3], main BG3: the code links its address as a symbol of its own. */
extern BgLayer target_021a0b0c;
extern M2C_UNK gMessageBank;
extern M2C_UNK gSaveWorkBuffer; /* gSaveManager.workBuffers[0] (wwdiy/save.h) */
extern M2C_UNK gSaveManagerHigh;
/* The text field backgrounds of the object name, the command and the info
 * text, loaded with the resources at target_021ef1d0. */
extern M2C_UNK target_021ef1d0;
extern M2C_UNK target_021ef368;
extern M2C_UNK target_021ef378;
extern M2C_UNK target_021ef388;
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
 * manager; ShowCreationModeControl keeps the session when it comes back
 * from there) and clears data_021a2c90 and data_021a2ca0. */
void ExitSceneWithAnimationMode0(MicrogameMaker *scene) {
    ReplaceSceneMode(scene->base.manager, 0x1C);
    gShipKind = 0;
    gShipPlaced = 0;
    gShipShowIntro = 1;
    M2C_FIELD(&target_0219f010, s8 *, STATE_PREVIEW_PLAYING) = 0;
}

/* Leaves the scene (ReturnToPreviousScene) and resets the work copy in
 * workBuffers[0]. */
void CloseSceneAndFlush(MicrogameMaker *scene) {
    ReturnToPreviousScene(scene->base.manager);
    M2C_FIELD(&target_0219f010, s8 *, STATE_PREVIEW_PLAYING) = 0;
    ClearAndInitRecord_0202e7c0(&gSaveWorkBuffer);
}

/* Loads the background of the text field of the tab shown into main BG0
 * and clears main BG3. */
void LoadEditorTextFieldTilemap(MicrogameMaker *scene) {
    s16 tab;

    LoadTwoResources(&target_021ef1d0);
    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        LoadScreenTilemap(&gBgLayers, &target_021ef368, 0, 0);
        break;
    case MAKER_TAB_ASSEMBLY:
        LoadScreenTilemap(&gBgLayers, &target_021ef378, 0, 0);
        break;
    case MAKER_TAB_INFO:
        LoadScreenTilemap(&gBgLayers, &target_021ef388, 0, 0);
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
    name = GetObjectName(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET), gMakerObject);
    if (name == 0) {
        name = GetMessageString(&gMessageBank, MSG_UNNAMED_OBJECT);
    }
    DrawSpriteText_020376c4(&scene->objectNameWidgets[OBJECT_NAME_LABEL], name, 0xE);
}
