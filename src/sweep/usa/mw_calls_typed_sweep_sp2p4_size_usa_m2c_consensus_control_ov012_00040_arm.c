/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerImportObjectPicker ov012_021e45a8_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetAnimationActive target_0200ee2c
#define GetFreeObjectTileCount target_0203135c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define DrawEditorPromptBackground target_02038ca0
#define LoadObjectPreviewFrames target_021e7208
#define ShowArtCapacityDigits target_021e87d4
#define LayoutMakerAnimationPreviews target_021e896c
#define UpdateMakerImportObjectButton target_021e9488
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

extern M2C_UNK target_021b5d24; /* gSaveManager.workBuffers[1] (wwdiy/save.h) */
extern s32 gMessageBank;
extern s32 gMakerObject;
extern s32 target_021ef1d0;
extern s32 target_021ef34c;
s8 * GetMessageString(M2C_UNK *, s32);
u16 GetFreeObjectTileCount(s32);
void LoadTwoResources(M2C_UNK *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetModeIfChanged(void *, s32);
void DrawEditorPromptBackground(void *, void *, s32);
void LoadObjectPreviewFrames(void *);
void target_021e7318(void *);
void ShowArtCapacityDigits(void *, u32);
void LayoutMakerAnimationPreviews(void *, s32, s32);
void UpdateMakerImportObjectButton(void *);

/* Opens the object picker (importList): draws the "pick an object" prompt
 * background, loads its tilemap into main BG0, shows the free capacity of
 * the work copy in workBuffers[1], hides the tabs and the other panels,
 * locks gameButtonList, marks every animation preview for redrawing and shows the
 * chosen object's previews and capacity, with help text 0xB0004. */
void OpenMakerImportObjectPicker(void *self) {
    /* Taking the scene as void * keeps the retail instruction order. */
    MicrogameMaker *scene = self;
    s32 i;

    DrawEditorPromptBackground(scene, &scene->promptImage, (s32) GetMessageString((M2C_UNK *) &gMessageBank, MAKER_MSG_PICK_IMPORT));
    target_021e7318(scene);
    LoadTwoResources((M2C_UNK *) &target_021ef1d0);
    LoadScreenTilemap(&gBgLayers, (M2C_UNK *) &target_021ef34c, 0, 0);
    ShowArtCapacityDigits(scene, (u32) GetFreeObjectTileCount((s32) &target_021b5d24));
    SetControlVisibility(&scene->tabGroup, 0);
    SetControlVisibility(&scene->artList, 0);
    SetControlVisibility(&scene->infoList, 0);
    SetControlVisibility(&scene->lengthPicker, 0);
    SetControlVisibility(&scene->gameButtonList, 0);
    SetControlVisibility(&scene->newPartPanel, 0);
    SetControlVisibility(&scene->partPanel, 0);
    SetControlVisibility(&scene->objectPanel, 0);
    scene->gameButtonList.flags = (u8) (scene->gameButtonList.flags | MAKER_LOCKED);
    SetControlVisibility(&scene->importList, 1);
    MoveWidgetToAbsolutePositionAlt(&scene->capacityList, 0, 0, 8U, 4U);
    SetAnimationActive(&scene->capacityList, 0);
    i = 0;
    do {
        scene->importAnimations[i] = 1;
        ++i;
    } while (i < 4);
    LoadObjectPreviewFrames(scene);
    LayoutMakerAnimationPreviews(scene, gMakerObject, 0);
    SetAnimationActive(&scene->costList, 0);
    UpdateMakerImportObjectButton(scene);
    SetModeIfChanged(MAKER_HELP_BAR(scene), (s32) GetMessageString((M2C_UNK *) &gMessageBank, MAKER_MSG_HELP_TEXT + 4));
}
