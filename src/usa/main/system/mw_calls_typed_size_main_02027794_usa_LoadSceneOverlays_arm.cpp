/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneOverlays main_02027794_usa_LoadSceneOverlays
#define FS_LoadOverlay target_020997cc
/* NAMES END */
#include "wwdiy/scene_manager.h"

extern "C" {
void FS_LoadOverlay(int, unsigned);
}

/* Factory helper for CreateScene: loads the overlays of a scene mode into
 * the overlay slots (the table is in wwdiy/scene_manager.h). Modes 0, 8 and
 * 29 live in the main binary or in an overlay already loaded. The
 * order of the cases is the retail one. */
extern "C" void LoadSceneOverlays(struct SceneFactory *factory, unsigned mode) {
  switch (mode) {
  case SCENE_MODE_TITLE:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov000));
    break;
  case SCENE_MODE_MAIN_MENU:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov001));
    break;
  case SCENE_MODE_MAKERMATIC:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov008));
    break;
  case SCENE_MODE_SHOP:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov002));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov029));
    break;
  case SCENE_MODE_DIY_STUDIO:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov003));
    break;
  case SCENE_MODE_COMPANY:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov004));
    break;
  case SCENE_MODE_CENTER:
    /* ov030 is loaded later by CreateScene when ov005 asks for it. */
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov005));
    break;
  case SCENE_MODE_FACTORY:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov006));
    break;
  case SCENE_MODE_GAME_MAKER:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov012));
    break;
  case SCENE_MODE_PAINT:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov017));
    break;
  case SCENE_MODE_GAME_MUSIC:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov018));
    break;
  case SCENE_MODE_MICROGAME_EDITOR:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov019));
    break;
  case SCENE_MODE_OBJECT_EDITOR:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov017));
    break;
  case SCENE_MODE_JOB_EDITOR:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov015));
    break;
  case SCENE_MODE_RECORD_MAKER:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov013));
    break;
  case SCENE_MODE_RECORD_MUSIC:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov018));
    break;
  case SCENE_MODE_COMIC_MAKER:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov014));
    break;
  case SCENE_MODE_PLAY_MONA:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov021));
    break;
  case SCENE_MODE_PLAY_JIMMY:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov022));
    break;
  case SCENE_MODE_PLAY_ASHLEY:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov023));
    break;
  case SCENE_MODE_PLAY_ORBULON:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov024));
    break;
  case SCENE_MODE_PLAY_NINE_VOLT:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov025));
    break;
  case SCENE_MODE_PLAY:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov020));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov026));
    break;
  case SCENE_MODE_RECORD_DJ:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov027));
    break;
  case SCENE_MODE_RECORD_ROOM:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov007));
    break;
  case SCENE_MODE_COMIC_PLAYER:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov028));
    break;
  case SCENE_MODE_SHIP:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov016));
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov029));
    break;
  case SCENE_MODE_MESSAGE_BOARD:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov009));
    break;
  case SCENE_MODE_DIY_DATA:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov010));
    break;
  case SCENE_MODE_STAFF_ROLL:
    FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov011));
    break;
  }
}
