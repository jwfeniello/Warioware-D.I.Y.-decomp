/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMenuBase main_020352c4_usa_m2c_context_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define vtable_IMenuBase_020c1998 target_020c1998
#define vtable_IMenuBase_020c19f8 target_020c19f8
#define vtable_IMenuBase_020c1a68 target_020c1a68
#define DestructCompositeInPlace target_02002090
#define DestructTilemap target_02008c44
#define DestructDisplayContainerBase target_02011b80
#define DestructDisplayContainer target_02012908
#define DestroySceneWidgetResources target_02035ad4
#define DestructMessageWindow target_0204364c
#define DestructTutorialBalloon target_02043f0c
/* NAMES END */
#include "wwdiy/scene.h"

extern int vtable_IMenuBase_020c1998;                /* IMenuBase's vtables: the scene, */
extern int vtable_IMenuBase_020c19f8;                /* its control */
extern int vtable_IMenuBase_020c1a68;                /* and its Task (virtual base) */
extern int target_020c1628;                /* the vtables of its base class */
extern int DestructImageBuffer();
extern int DestructCompositeInPlace();  /* a base class's destructor */
extern int DestructSoundPlayer();
extern int DestructTilemap();
extern int DestructMotion();            /* a motion's destructor */
extern int DestructDisplayContainerBase();
extern int DestructSprite();      /* CSprite's destructor */
extern int DestructDisplayContainer();
extern int DestroySceneWidgetResources();
extern int DestructMessageWindow();
extern int DestructTutorialBalloon();

/* The members of widgets[i] that need destroying: its motion and its sound
 * handle (DisplayObject in wwdiy/display.h). The offsets are summed first, as
 * in the retail code. */
#define WIDGET_MEMBER(scene, i, offset) \
    ((int)((unsigned char *)(scene) + ((unsigned long)&((SceneBase *)0)->widgets[i] + (offset))))
#define MOTION_OF(scene, i) WIDGET_MEMBER(scene, i, 0x24)
#define SOUND_OF(scene, i) WIDGET_MEMBER(scene, i, 0xC0)

/* The destructor of the scene base class IMenuBase (SceneBase) itself: frees
 * its files and destroys its members in the reverse order of
 * ConstructSceneBase. DestructSceneBase (0x0203553c) is the one that the
 * screens, the derived classes, call. */
void *DestructMenuBase(SceneBase *scene) {
    scene->vtable = &vtable_IMenuBase_020c1998;
    /* The Task follows the scene base. */
    *(int **)((unsigned char *)scene + sizeof(SceneBase)) = &vtable_IMenuBase_020c1a68;
    scene->control.vtable = &vtable_IMenuBase_020c19f8;
    DestroySceneWidgetResources(scene);
    DestructMessageWindow(scene->messageWindow);
    DestructTilemap(scene->barTilemap);
    DestructImageBuffer(&scene->barImages[1]);
    DestructImageBuffer(&scene->barImages[0]);
    DestructTutorialBalloon(scene->panel);
    DestructSoundPlayer(SOUND_OF(scene, 2));
    DestructMotion(MOTION_OF(scene, 2));
    DestructSoundPlayer(SOUND_OF(scene, 1));
    DestructMotion(MOTION_OF(scene, 1));
    DestructSoundPlayer(SOUND_OF(scene, 0));
    DestructMotion(MOTION_OF(scene, 0));
    DestructSprite((int)&scene->promptButtons[6]);
    DestructSprite((int)&scene->promptButtons[5]);
    DestructSprite((int)&scene->promptButtons[4]);
    DestructSprite((int)&scene->promptButtons[3]);
    DestructSprite((int)&scene->promptButtons[2]);
    DestructSprite((int)&scene->promptButtons[1]);
    DestructSprite((int)&scene->promptButtons[0]);
    DestructDisplayContainer(&scene->promptList);
    DestructSoundPlayer((int)scene->sounds[1]);
    DestructSoundPlayer((int)scene->sounds[0]);
    DestructDisplayContainerBase(&scene->control);
    DestructCompositeInPlace((int **)scene, &target_020c1628);
    return scene;
}
