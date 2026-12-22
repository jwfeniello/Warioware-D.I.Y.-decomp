#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_script.h"
#include "wwdiy/decls/main_system.h"

void ConstructDisplayFade();
void ConstructSceneBase();
void ConstructSavingWindow();
void ConstructMask();
void ConstructEventProc();
int ConstructEventObject();       /* CEventObj's constructor */
extern int target_020c295c;        /* the vtables of CEvent's base classes */

/* Builds the tutorial stage (C++ class CEvent, SCENE_MODE_TUTORIAL). */
EventScene *ConstructEventScene(EventScene *scene) {
    ConstructTask(scene->task);
    ConstructSceneBase(scene, &target_020c295c);
    scene->base.vtable = &vtable_CEvent_020c2afc;
    *(void **)scene->task = &vtable_CEvent_020c2bcc;
    scene->base.control.vtable = &vtable_CEvent;
    ConstructTilemap(&scene->promptFrame);
    ConstructDisplayContainerB(&scene->spriteList);
    __cxa_vec_ctor(scene->sprites, EVENT_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSavingWindow(&scene->savingSprite);
    ConstructSpriteB(&scene->hand);
    ConstructMask(&scene->mask);
    ConstructDisplayFade(&scene->fade);
    ConstructEventProc(&scene->script);
    __cxa_vec_ctor(scene->objects, EVENT_OBJECTS, sizeof(EventObject), ConstructEventObject, DestructEventObject);
    scene->spriteSet.files[0] = 0;
    scene->spriteSet.files[1] = 0;
    scene->spriteSet.cells = 0;
    scene->spriteSet.animations = 0;
    scene->nextLesson = -1;
    return scene;
}
