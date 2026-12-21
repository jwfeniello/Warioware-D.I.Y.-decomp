#include "wwdiy/comic_player.h"

/* Declared without prototypes, as the generated source had them. */
 ConstructImageBuffer();
 ConstructTask();
 ConstructTilemap();
 ConstructDisplayObjectB();
 ConstructDisplayContainerB();
 ConstructDisplayFade();
 ConstructSceneBase();
 __cxa_vec_ctor();
 ConstructSpriteB();
 DestructSprite();
 ConstructComicText();
 ConstructPalette();
 InitTileLayer();
 ConstructSoundPlayer();
 ShowButtonStateAndPlaySound();
 RestartComic();
 SetMotionReverse();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 GetTransferHolder();
/* data_ov028_021dfaac: the vtables the base class constructor gets;
 * 021dfcb4 the scene's vtable, 021dfd14 the control's (at 0x38), 021dfd84
 * the resource handle's. */
extern int target_021dfaac;
extern int vtable_CMPlay_021dfcb4;
extern int vtable_CMPlay;
extern int vtable_CMPlay_021dfd84;
int GetTransferWorkerHolder();
int Transfer_GetLinkLevel();

/* The scene constructor: builds the scene base, sets the three vtables,
 * builds every member and clears the sprite files, the page, the comic
 * pointer and the font files. */
ComicPlayer *ConstructComicPlayer(ComicPlayer *scene) {
    ConstructTask(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021dfaac);
    scene->base.vtable = &vtable_CMPlay_021dfcb4;
    scene->resourceVtable = &vtable_CMPlay_021dfd84;
    *(int **)&scene->base.control = &vtable_CMPlay;
    ConstructImageBuffer(&scene->canvas);
    ConstructTilemap(scene->frameTilemap);
    ConstructPalette(&scene->palette);
    ConstructDisplayContainerB(&scene->titleList);
    __cxa_vec_ctor(&scene->titleSprite, 1, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->buttonList);
    __cxa_vec_ctor(scene->buttons, 2, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayObjectB(&scene->widget2B20);
    ConstructSpriteB(&scene->pageNumber);
    ConstructSpriteB(&scene->transferCount);
    ConstructDisplayContainerB(&scene->list2EC8);
    ConstructComicText(&scene->titleText);
    ConstructComicText(&scene->subtitleText);
    ConstructDisplayFade(&scene->fade);
    InitTileLayer(&scene->preview);
    ConstructSoundPlayer(scene->sound);
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.cells = 0;
    scene->sprites.animations = 0;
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
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    RestartComic(scene, button);
    SetMotionReverse(&scene->buttons[0], 0);
    scene->base.control.flags = (unsigned char) (scene->base.control.flags | SCENE_CONTROL_LOCKED);
}

/* Shows transferCount while a transfer runs, with animation 17 minus a
 * count read from the transfer (Transfer_GetLinkLevel, probably on the
 * context GetTransferHolder returns), and hides it otherwise. */
void UpdateTransferCountDisplay(ComicPlayer *scene) {
    if (GetTransferWorkerHolder() != 0) {
        GetTransferHolder();
        SetSpriteAnimationIndex(scene->transferCount.image, (short) (0x11 - Transfer_GetLinkLevel()));
        SetControlVisibility(&scene->transferCount, 1);
        return;
    }
    SetControlVisibility(&scene->transferCount, 0);
}
