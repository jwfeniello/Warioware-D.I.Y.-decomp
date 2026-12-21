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
 __cxa_vec_ctor();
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
    __cxa_vec_ctor(scene->menuItems, 7, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->brandList);
    __cxa_vec_ctor(scene->brandSprites, 6, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->soundList);
    __cxa_vec_ctor(scene->soundOptions, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->micList);
    __cxa_vec_ctor(&scene->micMeter, 1, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->eraseList);
    __cxa_vec_ctor(scene->eraseSprites, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->buttonList);
    __cxa_vec_ctor(scene->buttons, 4, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
    ConstructDisplayContainerB(&scene->titleList);
    __cxa_vec_ctor(scene->titleSprites, 3, sizeof(FactorySprite), &ConstructSpriteB, &DestructSprite);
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
