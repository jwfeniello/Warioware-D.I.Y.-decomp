/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WatchPartnerRefusal ov005_021fe4c8_usa_UpdateControlCallbacks
#define ReadPartnerCommand target_021e5a34
#define gNoCallback target_020bfc00
#define StopSoundEffect target_02005bb0
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps2[], gNoCallback;
void StopSoundEffect(unsigned char *, int);
/* The command received (enum CenterLinkCommand); with `again` set it waits for
 * another one. */
unsigned char ReadPartnerCommand(CenterLink *, int again);
}

/* Step behind the question about the partner: if the partner refuses first,
 * the question closes and the refusal is shown. */
extern "C" void WatchPartnerRefusal(CenterScene *scene) {
  unsigned char command = ReadPartnerCommand(scene->link, 0);
  if (command != CENTER_LINK_NO)
    return;
  unsigned char taken = ReadPartnerCommand(scene->link, 1);
  StopSoundEffect(scene->soundA, 15);
  {
    SceneCallback onClose = CENTER_STEPS2(655) /* ShowRefusedByPartner */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
  }
  scene->requestStep = gNoCallback;
}
