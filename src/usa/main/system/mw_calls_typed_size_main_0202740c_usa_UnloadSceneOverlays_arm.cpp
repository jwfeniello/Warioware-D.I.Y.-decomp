/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnloadSceneOverlays main_0202740c_usa_UnloadSceneOverlays
#define FS_UnloadOverlay target_02099820
#define IsReturningToCenter target_021e09b8
#define IsCenterOverlayNeeded target_021e09d4
#define LeaveCenterNetworkIdle target_021e0b80
/* NAMES END */
#include "wwdiy/scene_manager.h"

extern "C" {
void FS_UnloadOverlay(int, unsigned);
int IsReturningToCenter(), IsCenterOverlayNeeded();
void LeaveCenterNetworkIdle();
}

/* Slot 2 of the scene factory (a scene was suspended), also called by slot
 * 1 when a scene leaves: unloads the overlays LoadSceneOverlays loaded for
 * the mode. For the Center (mode 7) it asks ov005 first: IsReturningToCenter
 * (0x021e09b8) and IsCenterOverlayNeeded (0x021e09d4) decide whether its network
 * part (LeaveCenterNetworkIdle), ov005 itself and ov030 go. */
extern "C" void UnloadSceneOverlays(struct SceneFactory *factory, unsigned mode) {
  switch (mode) {
  case SCENE_MODE_TITLE:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov000));
    break;
  case SCENE_MODE_MAIN_MENU:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov001));
    break;
  case SCENE_MODE_MAKERMATIC:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov008));
    break;
  case SCENE_MODE_SHOP:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov002));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov029));
    break;
  case SCENE_MODE_DIY_STUDIO:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov003));
    break;
  case SCENE_MODE_COMPANY:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov004));
    break;
  case SCENE_MODE_CENTER:
  {
    int keepNetwork = IsReturningToCenter();
    int centerLoaded = IsCenterOverlayNeeded();
    if (keepNetwork)
      LeaveCenterNetworkIdle();
    if (centerLoaded)
      FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov005));
    if (!keepNetwork)
      FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov030));
  } break;
  case SCENE_MODE_FACTORY:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov006));
    break;
  case SCENE_MODE_GAME_MAKER:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov012));
    break;
  case SCENE_MODE_PAINT:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov017));
    break;
  case SCENE_MODE_GAME_MUSIC:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov018));
    break;
  case SCENE_MODE_MICROGAME_EDITOR:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov019));
    break;
  case SCENE_MODE_OBJECT_EDITOR:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov017));
    break;
  case SCENE_MODE_JOB_EDITOR:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov015));
    break;
  case SCENE_MODE_RECORD_MAKER:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov013));
    break;
  case SCENE_MODE_RECORD_MUSIC:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov018));
    break;
  case SCENE_MODE_COMIC_MAKER:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov014));
    break;
  case SCENE_MODE_PLAY_MONA:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov021));
    break;
  case SCENE_MODE_PLAY_JIMMY:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov022));
    break;
  case SCENE_MODE_PLAY_ASHLEY:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov023));
    break;
  case SCENE_MODE_PLAY_ORBULON:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov024));
    break;
  case SCENE_MODE_PLAY_NINE_VOLT:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov025));
    break;
  case SCENE_MODE_PLAY:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov026));
    break;
  case SCENE_MODE_RECORD_DJ:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov027));
    break;
  case SCENE_MODE_RECORD_ROOM:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov007));
    break;
  case SCENE_MODE_COMIC_PLAYER:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov028));
    break;
  case SCENE_MODE_SHIP:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov016));
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov029));
    break;
  case SCENE_MODE_MESSAGE_BOARD:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov009));
    break;
  case SCENE_MODE_DIY_DATA:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov010));
    break;
  case SCENE_MODE_STAFF_ROLL:
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov011));
    break;
  }
}
