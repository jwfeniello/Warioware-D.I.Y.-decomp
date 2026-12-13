/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveSceneMode main_020273c0_usa_cppvirtual
/* NAMES END */
#include "wwdiy/scene_manager.h"

/* The scene factory's own virtual slots, as far as this file calls them. */
struct GameSceneFactory {
    virtual void create();
    virtual void leave();
    virtual int suspend(...);      /* slot 2, UnloadSceneOverlays */
};
extern "C" int target_021e0aa8(...);

/* Slot 1 of the scene factory: the scene of `mode` left the stack. For the
 * Center (mode 7) it first runs ov005's 0x021e0aa8 (probably its network
 * cleanup), then unloads the overlays through slot 2. */
extern "C" int LeaveSceneMode(GameSceneFactory *factory, int mode) {
  if (mode == SCENE_MODE_CENTER) {
    target_021e0aa8();
  }
  return factory->suspend(mode);
}
