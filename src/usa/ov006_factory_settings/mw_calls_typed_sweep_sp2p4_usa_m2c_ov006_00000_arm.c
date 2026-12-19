/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructFactoryScene ov006_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructDisplayContainerB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
#define ConstructDisplayObjectB target_0200dcd0
#define ConstructDisplayFade target_02011f90
#define ConstructMicInput target_020184f8
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define vtable_CFactory_021e1bb8 target_021e1bb8
#define vtable_CFactory target_021e1c18
#define vtable_CFactory_021e1c88 target_021e1c88
/* NAMES END */
#include "wwdiy/factory_settings.h"

/* Declared without prototypes, as the generated source had them. */
 ConstructImageBuffer();
 ConstructTask();
 ConstructTilemap();
 ConstructDisplayObjectB();
 ConstructDisplayContainerB();
 ConstructDisplayFade();
 ConstructMicInput();
 ConstructSceneBase();
 ConstructSavingWindow();
 ConstructKeyboard();
 ConstructArrayElements();
extern int ConstructSpriteB;
extern int DestructSprite;
/* data_ov006_021e18e4: the vtables the base class constructor and
 * destructor get (a table of seven); 021e1bb8 the scene's vtable,
 * 021e1c18 the control's (at 0x38), 021e1c88 the resource handle's. */
extern int target_021e18e4;
extern int vtable_CFactory_021e1bb8;
extern int vtable_CFactory;
extern int vtable_CFactory_021e1c88;

/* The scene constructor: builds the scene base, sets the three vtables,
 * builds every member (sprite lists with their sprite arrays, the
 * widget, the prompt sprite, the fade, the keyboard, the microphone input)
 * and clears the sprite files and the state. */
FactoryScene *ConstructFactoryScene(FactoryScene *scene) {
    ConstructTask(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021e18e4);
    scene->base.vtable = &vtable_CFactory_021e1bb8;
    scene->resourceVtable = &vtable_CFactory_021e1c88;
    *(int **)&scene->base.control = &vtable_CFactory;
    ConstructImageBuffer(&scene->windowImage);
    ConstructTilemap(scene->windowFrames[0]);
    ConstructTilemap(scene->windowFrames[1]);
    ConstructDisplayContainerB(&scene->menuList);
    ConstructArrayElements(scene->menuItems, 7, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->brandList);
    ConstructArrayElements(scene->brandSprites, 6, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->soundList);
    ConstructArrayElements(scene->soundOptions, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->micList);
    ConstructArrayElements(&scene->micMeter, 1, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->eraseList);
    ConstructArrayElements(scene->eraseSprites, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->buttonList);
    ConstructArrayElements(scene->buttons, 4, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->titleList);
    ConstructArrayElements(scene->titleSprites, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayObjectB(&scene->widget51E0);
    ConstructSavingWindow(&scene->promptSprite);
    ConstructDisplayFade(&scene->fade);
    ConstructKeyboard(&scene->keyboard);
    ConstructMicInput(&scene->micInput);
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.cells = 0;
    scene->sprites.animations = 0;
    scene->menuItem = 0;
    scene->eraseConfirmed = 0;
    return scene;
}
