/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructComicPlayer ov028_021de508_usa_m2c_sweep_sp2p4_byte
#define PressComicReplayButton ov028_021df380_usa_m2c_sweep_sp2p4_byte
#define UpdateTransferCountDisplay ov028_021df880_usa_m2c_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructComicText target_021de4e0
#define SetControlVisibility target_0200ea20
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define ConstructTilemap target_02008c18
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructPaletteResource target_02007930
#define InitWidgetArray target_0201683c
#define InitSoundHandle target_02005b54
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartComic target_021df3c4
#define SetAnimationActive target_0200ee2c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferContext_020263a8 target_020263a8
/* NAMES END */
#include "wwdiy/comic_player.h"

/* Declared without prototypes, as the generated source had them. */
 ConstructImageBuffer();
 ConstructResourceHandle();
 ConstructTilemap();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructSceneBase();
 ConstructArrayElements();
 ConstructWidgetList_02011758();
 DestructWidget_02012898();
 ConstructComicText();
 ConstructPaletteResource();
 InitWidgetArray();
 InitSoundHandle();
 ActivateButtonAndPlaySound();
 RestartComic();
 SetAnimationActive();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 GetTransferContext_020263b8();
/* data_ov028_021dfaac: the vtables the base class constructor gets;
 * 021dfcb4 the scene's vtable, 021dfd14 the control's (at 0x38), 021dfd84
 * the resource handle's. */
extern int target_021dfaac;
extern int target_021dfcb4;
extern int target_021dfd14;
extern int target_021dfd84;
int GetTransferContext_020263a8();
int Transfer_GetWord31A4();

/* The scene constructor: builds the scene base, sets the three vtables,
 * builds every member and clears the sprite files, the page, the comic
 * pointer and the font files. */
ComicPlayer *ConstructComicPlayer(ComicPlayer *scene) {
    ConstructResourceHandle(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021dfaac);
    scene->base.vtable = &target_021dfcb4;
    scene->resourceVtable = &target_021dfd84;
    *(int **)&scene->base.control = &target_021dfd14;
    ConstructImageBuffer(&scene->canvas);
    ConstructTilemap(scene->frameTilemap);
    ConstructPaletteResource(&scene->palette);
    ConstructMenuControlBaseB(&scene->titleList);
    ConstructArrayElements(&scene->titleSprite, 1, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->buttonList);
    ConstructArrayElements(scene->buttons, 2, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidget_0200dcd0(&scene->widget2B20);
    ConstructWidgetList_02011758(&scene->pageNumber);
    ConstructWidgetList_02011758(&scene->transferCount);
    ConstructMenuControlBaseB(&scene->list2EC8);
    ConstructComicText(&scene->titleText);
    ConstructComicText(&scene->subtitleText);
    ConstructListControl(&scene->fade);
    InitWidgetArray(&scene->preview);
    InitSoundHandle(scene->sound);
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.palette = 0;
    scene->sprites.characters = 0;
    scene->page = 0;
    scene->jingle = 0;
    scene->comic = 0;
    scene->font24File = 0;
    scene->font16File = 0;
    return scene;
}

/* COMIC_STEP_PRESS_REPLAY, the replay button's press handler: starts the
 * comic again from the title page, deactivates the back button and locks
 * the scene control's input. */
void PressComicReplayButton(ComicPlayer *scene, MenuSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    RestartComic(scene, button);
    SetAnimationActive(&scene->buttons[0], 0);
    scene->base.control.flags = (unsigned char) (scene->base.control.flags | SCENE_CONTROL_LOCKED);
}

/* Shows transferCount while a transfer runs, with animation 17 minus a
 * count read from the transfer (Transfer_GetWord31A4, probably on the
 * context GetTransferContext_020263b8 returns), and hides it otherwise. */
void UpdateTransferCountDisplay(ComicPlayer *scene) {
    if (GetTransferContext_020263a8() != 0) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(scene->transferCount.image, (short) (0x11 - Transfer_GetWord31A4()));
        SetControlVisibility(&scene->transferCount, 1);
        return;
    }
    SetControlVisibility(&scene->transferCount, 0);
}
