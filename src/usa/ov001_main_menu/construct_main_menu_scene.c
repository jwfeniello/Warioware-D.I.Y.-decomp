#include "wwdiy/main_menu.h"

/* All declared without prototypes, as in the matched code: with
 * prototypes the arguments of the last __cxa_vec_ctor call are
 * loaded in a different order. */
int ConstructTask();
int ConstructSoundPlayer();
int ConstructTilemap();
int ConstructDisplayContainerB();
int ConstructDisplayFade();
int ConstructSceneBase();
int ConstructEventProc();
int __cxa_vec_ctor();
int ConstructImageBuffer();
int DestructImageBuffer();
int DestructTilemap();
int ConstructSpriteB();
int DestructSprite();
/* The vtables: see SceneDestructor_021de6d8. */
extern int target_021e0690;
extern int vtable_CMainMenu_021e0aa8;
extern int vtable_CMainMenu;
extern int vtable_CMainMenu_021e0b78;

/* The main menu scene's constructor (scene mode 2): builds the scene base
 * and the members, and sets the picture scroll and zoom to their starting
 * values. */
void *ConstructMainMenuScene(MainMenu *menu) {
    ConstructTask(&menu->virtualBaseVtable);
    ConstructSceneBase(menu, &target_021e0690);
    *(int **)&menu->base.vtable = &vtable_CMainMenu_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &vtable_CMainMenu_021e0b78;
    *(int **)&menu->base.control.vtable = &vtable_CMainMenu;
    __cxa_vec_ctor(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    __cxa_vec_ctor(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), ConstructTilemap, DestructTilemap);
    ConstructTilemap(&menu->signTilemap);
    ConstructTilemap(&menu->windowTilemap);
    ConstructSoundPlayer(menu->sounds[0]);
    ConstructSoundPlayer(menu->sounds[1]);
    ConstructDisplayContainerB(&menu->buttonList);
    __cxa_vec_ctor(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->list36E4);
    __cxa_vec_ctor(menu->sprites37BC, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->list3A9C);
    __cxa_vec_ctor(menu->sprites3B74, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->signList);
    __cxa_vec_ctor(menu->sign, 1, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayFade(&menu->fade);
    ConstructEventProc(&menu->scriptPanel);
    menu->sprites.files[0] = 0;
    menu->sprites.files[1] = 0;
    menu->sprites.cells = 0;
    menu->sprites.animations = 0;
    menu->pictureLoaded = 0;
    menu->pictureFrames = 0;
    menu->zoomBg2 = 0x13E0;
    menu->zoomBg3 = 0x1000;
    menu->pendingSelection = MAIN_MENU_NO_SELECTION;
    menu->previousSelection = 0;
    menu->pictureSpeed = MAIN_MENU_PICTURE_SPEED;
    return menu;
}
