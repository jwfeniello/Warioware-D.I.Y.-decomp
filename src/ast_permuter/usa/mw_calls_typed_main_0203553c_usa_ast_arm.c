/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneBase main_0203553c_usa_ast
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define ConstructVirtualBaseWithVtt target_02002090
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define DestroyWidgetPanelMembers target_02043f0c
#define DestructImageBufferC target_02008c44
#define DestructTextLabel target_0204364c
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

extern unsigned char target_020c19f8[]; /* the scene control's vtable */
void ConstructVirtualBaseWithVtt(void *, void *);
void DestructWidgetList_02011b80(SceneList *);
void DestructWidgetList_02012908(SceneList *);
void DestroyWidgetPanelMembers(void *);
void DestroySoundHandle(void *);
void DestroyMemberAt20(void *);
void DestructWidget_02012898(SceneSprite *);
void DestructImageBuffer(CanvasSurface *);
void DestructImageBufferC(void *);
void DestructTextLabel(void *);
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
  base->control.vtable = target_020c19f8;
  DestroySceneWidgetResources(base);
  DestructTextLabel(base->messageWindow);
  DestructImageBufferC(base->barTilemap);
  DestructImageBuffer(&base->barImages[1]);
  DestructImageBuffer(&base->barImages[0]);
  DestroyWidgetPanelMembers(base->panel);
  DestroySoundHandle(base->widgets[2].sound);
  DestroyMemberAt20(base->widgets[2].motion);
  DestroySoundHandle(base->widgets[1].sound);
  DestroyMemberAt20(base->widgets[1].motion);
  DestroySoundHandle(base->widgets[0].sound);
  DestroyMemberAt20(base->widgets[0].motion);
  DestructWidget_02012898(&base->promptButtons[6]);
  DestructWidget_02012898(&base->promptButtons[5]);
  DestructWidget_02012898(&base->promptButtons[4]);
  DestructWidget_02012898(&base->promptButtons[3]);
  DestructWidget_02012898(&base->promptButtons[2]);
  DestructWidget_02012898(&base->promptButtons[1]);
  DestructWidget_02012898(&base->promptButtons[0]);
  DestructWidgetList_02012908(&base->promptList);
  DestroySoundHandle(base->sounds[1]);
  DestroySoundHandle(base->sounds[0]);
  DestructWidgetList_02011b80(&base->control);
  ConstructVirtualBaseWithVtt(scene, vtt + 8);
  return scene;
}
