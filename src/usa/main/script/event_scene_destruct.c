#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_script.h"
#include "wwdiy/decls/main_system.h"

extern int target_020c295c;        /* the vtables of CEvent's base classes */
void UnloadEventScene(EventScene *);

/* Destroys the tutorial stage (CEvent): frees what it loaded, then its
 * members in reverse order of construction and the scene base. */
void *DestructEventScene(EventScene *scene) {
    scene->base.vtable = &vtable_CEvent_020c2afc;
    *(void **)scene->task = &vtable_CEvent_020c2bcc;
    scene->base.control.vtable = &vtable_CEvent;
    UnloadEventScene(scene);
    __cxa_vec_cleanup(scene->objects, EVENT_OBJECTS, sizeof(EventObject), DestructEventObject);
    DestructEventProc(&scene->script);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask(&scene->mask);
    DestructSprite(&scene->hand);
    DestructSavingWindow(&scene->savingSprite);
    __cxa_vec_cleanup(scene->sprites, EVENT_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->spriteList);
    DestructTilemap(&scene->promptFrame);
    DestructSceneBase(scene, &target_020c295c);
    return scene;
}

/* The same, and frees the scene (the deleting destructor). */
void *DeleteEventScene(EventScene *scene) {
    scene->base.vtable = &vtable_CEvent_020c2afc;
    *(void **)scene->task = &vtable_CEvent_020c2bcc;
    scene->base.control.vtable = &vtable_CEvent;
    UnloadEventScene(scene);
    __cxa_vec_cleanup(scene->objects, EVENT_OBJECTS, sizeof(EventObject), DestructEventObject);
    DestructEventProc(&scene->script);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask(&scene->mask);
    DestructSprite(&scene->hand);
    DestructSavingWindow(&scene->savingSprite);
    __cxa_vec_cleanup(scene->sprites, EVENT_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->spriteList);
    DestructTilemap(&scene->promptFrame);
    DestructSceneBase(scene, &target_020c295c);
    OperatorDelete_02002878(scene);
    return scene;
}
