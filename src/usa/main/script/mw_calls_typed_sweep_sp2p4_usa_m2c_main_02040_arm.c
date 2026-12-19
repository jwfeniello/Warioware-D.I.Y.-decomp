/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructEventScene main_0204d474_usa_m2c_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructTask target_0200138c
#define ConstructTilemap target_02008c18
#define ConstructDisplayContainerB target_0200feb4
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructEventObject target_0204f474
#define vtable_CEvent_020c2afc target_020c2afc
#define vtable_CEvent target_020c2b5c
#define vtable_CEvent_020c2bcc target_020c2bcc
#define DestructSprite target_02012898
#define DestructEventObject target_0204d470
/* NAMES END */
#include "wwdiy/event_script.h"

/* Declared without prototypes: with them the compiler orders the address
 * loads differently. */
void ConstructTask();
void ConstructTilemap();
void ConstructDisplayContainerB();
int ConstructSpriteB();
void ConstructDisplayFade();
void ConstructSceneBase();
void ConstructSavingWindow();
void ConstructMask();
void ConstructEventProc();
void ConstructArrayElements();
int ConstructEventObject();       /* CEventObj's constructor */
extern int target_020c295c;        /* the vtables of CEvent's base classes */
extern int vtable_CEvent_020c2afc;        /* CEvent's vtables: the scene, */
extern int vtable_CEvent;        /* its control (base class at 0x38) */
extern int vtable_CEvent_020c2bcc;        /* and its virtual base Task */
void DestructSprite();
void DestructEventObject();

/* Builds the tutorial stage (C++ class CEvent, SCENE_MODE_TUTORIAL). */
EventScene *ConstructEventScene(EventScene *scene) {
    ConstructTask(scene->task);
    ConstructSceneBase(scene, &target_020c295c);
    scene->base.vtable = &vtable_CEvent_020c2afc;
    *(void **)scene->task = &vtable_CEvent_020c2bcc;
    scene->base.control.vtable = &vtable_CEvent;
    ConstructTilemap(&scene->promptFrame);
    ConstructDisplayContainerB(&scene->spriteList);
    ConstructArrayElements(scene->sprites, EVENT_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSavingWindow(&scene->savingSprite);
    ConstructSpriteB(&scene->hand);
    ConstructMask(&scene->mask);
    ConstructDisplayFade(&scene->fade);
    ConstructEventProc(&scene->script);
    ConstructArrayElements(scene->objects, EVENT_OBJECTS, sizeof(EventObject), ConstructEventObject, DestructEventObject);
    scene->spriteSet.files[0] = 0;
    scene->spriteSet.files[1] = 0;
    scene->spriteSet.cells = 0;
    scene->spriteSet.animations = 0;
    scene->nextLesson = -1;
    return scene;
}
