/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerImportObjectPicker ov012_021e45a8_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMotionReverse target_0200ee2c
#define gWorkCreation target_021b5d24
#define str_Menu_GTH target_021ef1d0
#define str_GTHObject_NSCR target_021ef34c
#define GetFreeObjectTileCount target_0203135c
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define MoveDisplayObjectTo target_0200f084
#define SetHelpText target_020176c4
#define DrawPromptTextLayer target_02038ca0
#define LoadObjectPreviewFrames target_021e7208
#define DrawMakerObjectIcons target_021e7318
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
#include "wwdiy/microgame_maker.h"

extern s32 gWorkCreation; /* gSaveManager.workBuffers[1] (wwdiy/save.h) */
extern s32 gMessageBank;
extern s32 gMakerObject;
extern s32 str_Menu_GTH;
extern s32 str_GTHObject_NSCR;
s8 * GetMessageString(s32 *, s32);
u16 GetFreeObjectTileCount(s32);
void SetRomDirectory(s32 *);
void LoadScreenTilemap(void *, s32 *, s32, s32);
void SetControlVisibility(void *, s32);
void SetMotionReverse(void *, s32);
void MoveDisplayObjectTo(void *, s16, s32, u16, u8);
void SetHelpText(void *, s32);
void DrawPromptTextLayer(void *, void *, s32);
void LoadObjectPreviewFrames(void *);
void DrawMakerObjectIcons(void *);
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

    DrawPromptTextLayer(scene, &scene->promptImage, GetMessageString((s32 *) &gMessageBank, MAKER_MSG_PICK_IMPORT));
    DrawMakerObjectIcons(scene);
    SetRomDirectory((s32 *) &str_Menu_GTH);
    LoadScreenTilemap(&gBgLayers, (s32 *) &str_GTHObject_NSCR, 0, 0);
    ShowArtCapacityDigits(scene, (u32) GetFreeObjectTileCount(&gWorkCreation));
    SetControlVisibility(&scene->tabGroup, 0);
    SetControlVisibility(&scene->artList, 0);
    SetControlVisibility(&scene->infoList, 0);
    SetControlVisibility(&scene->lengthPicker, 0);
    SetControlVisibility(&scene->gameButtonList, 0);
    SetControlVisibility(&scene->newPartPanel, 0);
    SetControlVisibility(&scene->partPanel, 0);
    SetControlVisibility(&scene->objectPanel, 0);
    scene->gameButtonList.flags |= MAKER_LOCKED;
    SetControlVisibility(&scene->importList, 1);
    MoveDisplayObjectTo(&scene->capacityList, 0, 0, 8U, 4U);
    SetMotionReverse(&scene->capacityList, 0);
    for (i = 0; i < 4; i++) {
        scene->importAnimations[i] = 1;
    }
    LoadObjectPreviewFrames(scene);
    LayoutMakerAnimationPreviews(scene, gMakerObject, 0);
    SetMotionReverse(&scene->costList, 0);
    UpdateMakerImportObjectButton(scene);
    SetHelpText(MAKER_HELP_BAR(scene), GetMessageString((s32 *) &gMessageBank, MAKER_MSG_HELP_TEXT + 4));
}
