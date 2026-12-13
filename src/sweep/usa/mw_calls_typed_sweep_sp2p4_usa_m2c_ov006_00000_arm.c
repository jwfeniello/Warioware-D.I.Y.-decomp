/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructFactoryScene ov006_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define ConstructWaveChannel target_020184f8
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
/* NAMES END */
#include "wwdiy/factory_settings.h"

/* Declared without prototypes, as the generated source had them. */
 ConstructImageBuffer();
 ConstructResourceHandle();
 ConstructTilemap();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructWaveChannel();
 ConstructSceneBase();
 ConstructPromptSprite();
 ConstructKeyboard();
 ConstructArrayElements();
extern int ConstructWidgetList_02011758;
extern int DestructWidget_02012898;
/* data_ov006_021e18e4: the vtables the base class constructor and
 * destructor get (a table of seven); 021e1bb8 the scene's vtable,
 * 021e1c18 the control's (at 0x38), 021e1c88 the resource handle's. */
extern int target_021e18e4;
extern int target_021e1bb8;
extern int target_021e1c18;
extern int target_021e1c88;

/* The scene constructor: builds the scene base, sets the three vtables,
 * builds every member (sprite lists with their sprite arrays, the
 * widget, the prompt sprite, the fade, the keyboard, the microphone input)
 * and clears the sprite files and the state. */
FactoryScene *ConstructFactoryScene(FactoryScene *scene) {
    ConstructResourceHandle(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021e18e4);
    scene->base.vtable = &target_021e1bb8;
    scene->resourceVtable = &target_021e1c88;
    *(int **)&scene->base.control = &target_021e1c18;
    ConstructImageBuffer(&scene->windowImage);
    ConstructTilemap(scene->windowFrames[0]);
    ConstructTilemap(scene->windowFrames[1]);
    ConstructMenuControlBaseB(&scene->menuList);
    ConstructArrayElements(scene->menuItems, 7, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->brandList);
    ConstructArrayElements(scene->brandSprites, 6, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->soundList);
    ConstructArrayElements(scene->soundOptions, 3, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->micList);
    ConstructArrayElements(&scene->micMeter, 1, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->eraseList);
    ConstructArrayElements(scene->eraseSprites, 3, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->buttonList);
    ConstructArrayElements(scene->buttons, 4, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->titleList);
    ConstructArrayElements(scene->titleSprites, 3, sizeof(FactorySprite), &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructWidget_0200dcd0(&scene->widget51E0);
    ConstructPromptSprite(&scene->promptSprite);
    ConstructListControl(&scene->fade);
    ConstructKeyboard(&scene->keyboard);
    ConstructWaveChannel(&scene->micInput);
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.palette = 0;
    scene->sprites.characters = 0;
    scene->menuItem = 0;
    scene->eraseConfirmed = 0;
    return scene;
}
