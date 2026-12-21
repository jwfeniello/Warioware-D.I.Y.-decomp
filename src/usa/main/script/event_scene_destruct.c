#include "wwdiy/event_script.h"

/* Types of the destructors as the retail compiler saw them. */
int *DestructDisplayContainer(void *);
int *DestructMask(void *);
int *DestructEventProc(void *);
extern int target_020c295c;        /* the vtables of CEvent's base classes */
extern int vtable_CEvent_020c2afc;        /* CEvent's vtables: the scene, */
extern int vtable_CEvent;        /* its control (base class at 0x38) */
extern int vtable_CEvent_020c2bcc;        /* and its virtual base Task */
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
int DestructSavingWindow(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestructEventObject(void);     /* CEventObj's destructor */
void UnloadEventScene(EventScene *);
void __cxa_vec_cleanup(void *, int count, int size, void *destructor);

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
