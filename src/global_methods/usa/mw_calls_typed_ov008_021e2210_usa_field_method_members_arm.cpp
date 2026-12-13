/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGameLengthScreen ov008_021e2210_usa_field_method_members
#define LoadScreenTilemap target_02009380
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DestructTilemap target_02008c44
#define LoadTwoResources target_0200136c
#define ConstructTilemap target_02008c18
#define CopyTilemap target_02008fe0
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawEditorPromptBackground target_02038ca0
#define StartGameLengthDemo target_021e2464
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned int u32;
typedef int s32;

extern "C" s32 gMessageBank;
extern "C" s32 target_021e63a4;   /* "Menu/Studio" */
extern "C" s32 target_021e6434;   /* "StudioBack0.NSCR" */
extern "C" s32 target_021e6514;   /* "StudioG1.NSCR" */
extern "C" char * GetMessageString(s32 *, s32);
extern "C" void * DestructTilemap(void *);
extern "C" void LoadTwoResources(s32 *);
extern "C" void ConstructTilemap(void *);
extern "C" void CopyTilemap(void *, s32, s32, void *);
extern "C" void LoadScreenTilemap(void *, s32 *, s32, s32);
extern "C" void EnableButtonAndRefresh(void *);
extern "C" void SetAnimationActive(void *, s32);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void DrawEditorPromptBackground(void *, void *, s32);
extern "C" void StartGameLengthDemo(void *);

/* SetControlVisibility (0x0200ea20), called as a member function of the
 * control, as the retail code was matched; the class name is part of the
 * link name the build resolves. */
struct Object_0200ea20 {
    void method_0200ea20(s32 visible);
};
#define SHOW(control, visible) ((Object_0200ea20 *)(control))->method_0200ea20((s32)(visible))

/* Opens the length screen (MAKERMATIC_CB_OPEN_LENGTH), after a new game was
 * named: chooses the short length, hides the keyboard, loads the game
 * background and copies StudioBack0's frame onto sub BG2, shows the
 * short demonstration and the two options, enables OK and cancel, hides
 * the edit and new buttons, starts the demonstration, puts the length
 * cursor on the chosen option and asks "Set to what game length?". */
extern "C" void OpenGameLengthScreen(MakerMatic *scene) {
    BgLayer tilemap;
    s32 isShort;
    s32 isLong;

    scene->length = MAKERMATIC_LENGTH_SHORT;
    SHOW(&scene->keyboard, 0);
    LoadTwoResources(&target_021e63a4);
    LoadScreenTilemap(gBgLayers, &target_021e6514, 0, 0);
    ConstructTilemap(&tilemap);
    LoadScreenTilemap(&tilemap, &target_021e6434, 0, 0);
    CopyTilemap(&gSubBg2, 4, 4, &tilemap);
    if (scene->length == MAKERMATIC_LENGTH_SHORT) {
        isShort = 1;
    } else {
        isShort = 0;
    }
    SHOW(&scene->shortList, isShort);
    if (scene->length == MAKERMATIC_LENGTH_LONG) {
        isLong = 1;
    } else {
        isLong = 0;
    }
    SHOW(&scene->longList, isLong);
    SHOW(&scene->lengthList, 1);
    EnableButtonAndRefresh(&scene->slotButtons[MAKERMATIC_SLOT_OK]);
    SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL], 1);
    SHOW(&scene->slotButtons[MAKERMATIC_SLOT_NEW], 0);
    SHOW(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 0);
    StartGameLengthDemo(scene);
    /* The option is addressed from the array as bytes, as the retail code
     * computes it. */
    MoveControlToControl(&scene->lengthSprites[MAKERMATIC_LENGTH_CURSOR],
                         (void *)((scene->length * MAKERMATIC_SPRITE_SIZE) + (s32)scene->lengthSprites));
    DrawEditorPromptBackground(scene, &scene->messageImage, (s32)GetMessageString(&gMessageBank, MAKERMATIC_MSG_LENGTH));
    DestructTilemap(&tilemap);
}
