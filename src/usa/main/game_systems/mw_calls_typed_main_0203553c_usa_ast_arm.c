/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneBase main_0203553c_usa_ast
#define DestructSprite target_02012898
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define vtable_IMenuBase_020c19f8 target_020c19f8
#define DestructCompositeInPlace target_02002090
#define DestructDisplayContainerBase target_02011b80
#define DestructDisplayContainer target_02012908
#define DestructTutorialBalloon target_02043f0c
#define DestructTilemap target_02008c44
#define DestructMessageWindow target_0204364c
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
#include "wwdiy/scene.h"

/* The table of vtables (VTT) a derived class passes to its base destructor:
 * [0] the scene's vtable, [2..] the stream base's VTT, [5] the vtable of the
 * virtual base, found at the offset in vtable[-3]. */
typedef struct SceneVtt {
    int scene;
    int pad4;
    unsigned char streamBase[0x14 - 0x8];
    int virtualBase;               /* 0x14 */
} SceneVtt;

extern unsigned char vtable_IMenuBase_020c19f8[]; /* the scene control's vtable */
void DestructCompositeInPlace(void *, void *);
void DestructDisplayContainerBase(SceneList *);
void DestructDisplayContainer(SceneList *);
void DestructTutorialBalloon(void *);
void DestructSoundPlayer(void *);
void DestructMotion(void *);
void DestructSprite(SceneSprite *);
void DestructImageBuffer(CanvasSurface *);
void DestructTilemap(void *);
void DestructMessageWindow(void *);
void DestroySceneWidgetResources(SceneBase *);

/* The base-object destructor of SceneBase, called by a derived scene's
 * destructor with its VTT: sets the vtables from `vtt` (the virtual base's
 * through vtable[-3]), then does what DestructSceneControlBaseDeleting does,
 * without freeing the object. The vtable stores keep their byte-pointer
 * shape and the unsigned long copy: the plain form (vtable[-3] through an
 * int pointer) compiles differently. */
unsigned char *DestructSceneBase(unsigned char *scene, unsigned char *vtt)
{
  int vtable;
  unsigned long vtableAddress;
  SceneBase *base = (SceneBase *)scene;
  vtable = (*((int *) scene) = *((int *) vtt));
  vtableAddress = vtable;
  *((int *) (scene + (*((int *) (vtableAddress + (-0xc)))))) = ((SceneVtt *)vtt)->virtualBase;
  base->control.vtable = vtable_IMenuBase_020c19f8;
  DestroySceneWidgetResources(base);
  DestructMessageWindow(base->messageWindow);
  DestructTilemap(base->barTilemap);
  DestructImageBuffer(&base->barImages[1]);
  DestructImageBuffer(&base->barImages[0]);
  DestructTutorialBalloon(base->panel);
  DestructSoundPlayer(base->widgets[2].sound);
  DestructMotion(base->widgets[2].motion);
  DestructSoundPlayer(base->widgets[1].sound);
  DestructMotion(base->widgets[1].motion);
  DestructSoundPlayer(base->widgets[0].sound);
  DestructMotion(base->widgets[0].motion);
  DestructSprite(&base->promptButtons[6]);
  DestructSprite(&base->promptButtons[5]);
  DestructSprite(&base->promptButtons[4]);
  DestructSprite(&base->promptButtons[3]);
  DestructSprite(&base->promptButtons[2]);
  DestructSprite(&base->promptButtons[1]);
  DestructSprite(&base->promptButtons[0]);
  DestructDisplayContainer(&base->promptList);
  DestructSoundPlayer(base->sounds[1]);
  DestructSoundPlayer(base->sounds[0]);
  DestructDisplayContainerBase(&base->control);
  DestructCompositeInPlace(scene, vtt + 8);
  return scene;
}
