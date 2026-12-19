/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMainMenuScene ov001_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructTilemap target_02008c18
#define ConstructSoundPlayer target_02005b54
#define ConstructTask target_0200138c
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructEventProc target_02046ad8
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define vtable_CMainMenu_021e0aa8 target_021e0aa8
#define vtable_CMainMenu target_021e0b08
#define vtable_CMainMenu_021e0b78 target_021e0b78
/* NAMES END */
#include "wwdiy/main_menu.h"

/* All declared without prototypes, as in the matched code: with
 * prototypes the arguments of the last ConstructArrayElements call are
 * loaded in a different order. */
int ConstructTask();
int ConstructSoundPlayer();
int ConstructTilemap();
int ConstructDisplayContainerB();
int ConstructDisplayFade();
int ConstructSceneBase();
int ConstructEventProc();
int ConstructArrayElements();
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
    ConstructArrayElements(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), ConstructTilemap, DestructTilemap);
    ConstructTilemap(&menu->signTilemap);
    ConstructTilemap(&menu->windowTilemap);
    ConstructSoundPlayer(menu->sounds[0]);
    ConstructSoundPlayer(menu->sounds[1]);
    ConstructDisplayContainerB(&menu->buttonList);
    ConstructArrayElements(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->list36E4);
    ConstructArrayElements(menu->sprites37BC, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->list3A9C);
    ConstructArrayElements(menu->sprites3B74, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&menu->signList);
    ConstructArrayElements(menu->sign, 1, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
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
