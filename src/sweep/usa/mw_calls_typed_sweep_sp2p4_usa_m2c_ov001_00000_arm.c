/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMainMenuScene ov001_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructTilemap target_02008c18
#define InitSoundHandle target_02005b54
#define ConstructResourceHandle target_0200138c
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructEventProc target_02046ad8
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
/* NAMES END */
#include "wwdiy/main_menu.h"

/* All declared without prototypes, as in the matched code: with
 * prototypes the arguments of the last ConstructArrayElements call are
 * loaded in a different order. */
int ConstructResourceHandle();
int InitSoundHandle();
int ConstructTilemap();
int ConstructMenuControlBaseB();
int ConstructListControl();
int ConstructSceneBase();
int ConstructEventProc();
int ConstructArrayElements();
int ConstructImageBuffer();
int DestructImageBuffer();
int DestructTilemap();
int ConstructWidgetList_02011758();
int DestructWidget_02012898();
/* The vtables: see SceneDestructor_021de6d8. */
extern int target_021e0690;
extern int target_021e0aa8;
extern int target_021e0b08;
extern int target_021e0b78;

/* The main menu scene's constructor (scene mode 2): builds the scene base
 * and the members, and sets the picture scroll and zoom to their starting
 * values. */
void *ConstructMainMenuScene(MainMenu *menu) {
    ConstructResourceHandle(&menu->virtualBaseVtable);
    ConstructSceneBase(menu, &target_021e0690);
    *(int **)&menu->base.vtable = &target_021e0aa8;
    *(int **)&menu->virtualBaseVtable = &target_021e0b78;
    *(int **)&menu->base.control.vtable = &target_021e0b08;
    ConstructArrayElements(menu->pictures, MAIN_MENU_OPTIONS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(menu->pictureTilemaps, MAIN_MENU_OPTIONS, sizeof(MainMenuTilemap), ConstructTilemap, DestructTilemap);
    ConstructTilemap(&menu->signTilemap);
    ConstructTilemap(&menu->windowTilemap);
    InitSoundHandle(menu->sounds[0]);
    InitSoundHandle(menu->sounds[1]);
    ConstructMenuControlBaseB(&menu->buttonList);
    ConstructArrayElements(menu->buttons, MAIN_MENU_BUTTONS, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->list36E4);
    ConstructArrayElements(menu->sprites37BC, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->list3A9C);
    ConstructArrayElements(menu->sprites3B74, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&menu->signList);
    ConstructArrayElements(menu->sign, 1, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(&menu->fade);
    ConstructEventProc(&menu->scriptPanel);
    menu->sprites.files[0] = 0;
    menu->sprites.files[1] = 0;
    menu->sprites.palette = 0;
    menu->sprites.characters = 0;
    menu->pictureLoaded = 0;
    menu->pictureFrames = 0;
    menu->zoomBg2 = 0x13E0;
    menu->zoomBg3 = 0x1000;
    menu->pendingSelection = MAIN_MENU_NO_SELECTION;
    menu->previousSelection = 0;
    menu->pictureSpeed = MAIN_MENU_PICTURE_SPEED;
    return menu;
}
