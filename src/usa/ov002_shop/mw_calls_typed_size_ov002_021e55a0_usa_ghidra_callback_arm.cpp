/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickStageScoresDelay ov002_021e55a0_usa_ghidra_callback
#define ShowStagePlate target_021e5fb0_a1
#define ShowStageScorePanel target_021eafa8_a2
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void ShowStagePlate(ShopScene *);
extern "C" void ShowStageScorePanel(ShopScene *, int);

/* Step of the score list (step 133, set by SetControlCallback_021e65b4):
 * counts scoreDelay down; at 0 sets SHOP_FLAG_BADGE_SHOWN, shows the
 * stage's score digits and the stage plate (ShowStagePlate), and
 * stops. */
extern "C" void TickStageScoresDelay(ShopScene *scene, ShopControl *control)
{
  if (scene->scoreDelay == 0) {
    scene->flags = scene->flags | SHOP_FLAG_BADGE_SHOWN;
    ShowStageScorePanel(scene, 1);
    ShowStagePlate(scene);
    *reinterpret_cast<Callback *>(&control->step) = 0;
    return;
  }
  scene->scoreDelay = scene->scoreDelay - 1;
  return;
}
