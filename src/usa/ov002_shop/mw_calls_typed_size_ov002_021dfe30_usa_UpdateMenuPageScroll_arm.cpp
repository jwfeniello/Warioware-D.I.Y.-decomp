/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShopFrame ov002_021dfe30_usa_UpdateMenuPageScroll
#define HideLayerForZoom target_021eb3c0
#define gTutorialScript target_021cc990
#define IsTutorialScriptDone target_02034e88
#define UpdateSceneLayerScroll target_02038cf0
#define UpdatePreviewMusic target_021ec888
#define UpdateMessageWindow target_020437b0
#define UpdatePromptPaletteCycle target_020378f8
#define UpdateScrollWithSpeedButton target_02038d04
#define SetControlVisibility target_0200ea20
#define SetMenuZoomScale target_021eb3fc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Bits of the message window's byte at +0xCC (SceneBase.messageWindow;
 * 0x24B4 in the scene). */
struct MessageWindowFlags {
  u8 low : 3, focus : 1, rest : 4;
};
/* The scene's control's virtual functions: slot 3 updates it. */
struct ControlVirtuals {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};
extern "C" {
extern u8 gTutorialScript[];  /* the tutorial script state */
int IsTutorialScriptDone(u8 *);
void UpdateSceneLayerScroll(ShopScene *), UpdatePreviewMusic(ShopScene *), UpdateMessageWindow(u8 *),
    UpdatePromptPaletteCycle(ShopScene *, int, int), UpdateScrollWithSpeedButton(ShopScene *),
    SetControlVisibility(MenuSprite *, int), SetMenuZoomScale(ShopScene *), HideLayerForZoom(ShopScene *);
}
/* Bit 0 of the byte at +0x2C of a sprite (inside its motion). */
struct MotionState {
  u8 active : 1, other : 7;
};

/* The shop's frame update (vtable slot 5): scrolls the layers, advances
 * the shop music while it plays, updates the message window and the
 * scene's control (passing the frame time kept in the virtual base),
 * cycles the prompt palette, and shows sprites17900[1] while the message
 * window has the focus and no tutorial runs. Then moves the zoom one step
 * towards zoomTarget; on reaching it, HideLayerForZoom. The virtual base
 * is found through the vtable (offset at vtable[-3]), as C++ does. */
extern "C" void UpdateShopFrame(ShopScene *scene) {
  u8 *s = (u8 *)scene;
  UpdateSceneLayerScroll(scene);
  if (scene->musicPlaying)
    UpdatePreviewMusic(scene);
  UpdateMessageWindow(scene->base.messageWindow);
  ((ControlVirtuals *)&scene->base.control)->update(*(int *)(s + (*(int **)s)[-3] + 28));
  UpdatePromptPaletteCycle(scene, 16, *(int *)(s + (*(int **)s)[-3] + 28));
  if (*(int *)(scene->base.helpText + 0x40)) /* SceneBase + 0x2324 */
    UpdateScrollWithSpeedButton(scene);
  if (!IsTutorialScriptDone(gTutorialScript) &&
      !((MotionState *)((u8 *)&scene->sprites17900[0] + 0x2c))->active)
    SetControlVisibility(&scene->sprites17900[1],
                         ((MessageWindowFlags *)(scene->base.messageWindow + 0xcc))->focus);
  if (scene->zoom == scene->zoomTarget)
    return;
  scene->zoom += scene->zoomStep;
  SetMenuZoomScale(scene);
  if ((scene->zoomStep > 0 && scene->zoom >= scene->zoomTarget) ||
      (scene->zoomStep < 0 && scene->zoom <= scene->zoomTarget)) {
    scene->zoom = scene->zoomTarget;
    HideLayerForZoom(scene);
  }
}
