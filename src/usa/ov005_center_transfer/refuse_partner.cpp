#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"

/* Entries of the callback table, by number. */
#define gStep48WaitRefusalSent RefusePartner_data_02205120
extern "C" {
extern SceneCallback gCenterSteps[], gStep48WaitRefusalSent;
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    StartLinkStep(CenterScene *, SceneCallback),
    ShowPromptPlain(CenterScene *, MenuSprite *, SceneCallback onClose);
}

/* No to the question about the partner: tells the partner, behind "Please
 * wait!". */
extern "C" void RefusePartner(CenterScene *scene) {
  StartLinkStep(scene, gStep48WaitRefusalSent);
  WatchLink(scene, 1, 1, gCenterSteps[3] /* CancelPartnerSearch */);
  SendLinkCommand(scene, CENTER_LINK_NO);
  MenuSprite *box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x93)), box,
                  &scene->baseWindow1);
  SceneCallback onClose = gCenterSteps[46] /* RestartPartnerSearch */;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  SceneCallback *const closing = &onClose;
  box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  ShowPromptPlain(scene, box, *closing);
}
