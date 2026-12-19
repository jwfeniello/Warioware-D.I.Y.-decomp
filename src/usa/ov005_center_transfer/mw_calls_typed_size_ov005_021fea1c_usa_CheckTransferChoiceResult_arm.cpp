/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasPartnerAccepted ov005_021fea1c_usa_CheckTransferChoiceResult
#define gNoCallback target_020bfc00
#define AreHandlesDone target_021fe940
#define StopSoundEffect target_02005bb0
#define ReadPartnerCommand target_021e5a34
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
int AreHandlesDone(CenterScene *, int commands, int send, int receive);
void StopSoundEffect(unsigned char *, int);
int ReadPartnerCommand(CenterLink *, int again);
}

/* Whether the partner has answered yes. `send` also waits until the own answer
 * has gone out; `receive` 0 only waits for that. On a no, the window closes
 * and ShowRefusedByPartner follows when `closes` is set; otherwise a no counts
 * as an answer, too. */
extern "C" int HasPartnerAccepted(CenterScene *scene, int closes, int send, int receive) {
  if (AreHandlesDone(scene, 1, send, receive)) {
    if (receive) {
      int command = ReadPartnerCommand(scene->link, 1);
      if (command == CENTER_LINK_YES)
        return 1;
      if (command == CENTER_LINK_NO) {
        if (closes) {
          StopSoundEffect(scene->soundA, 15);
          SceneCallback onClose = gCenterSteps[39] /* ShowRefusedByPartner */;
          onClose.adjust -= SCENE_CALLBACK_ADJUST;
          scene->base.onClose = onClose;
          scene->requestStep = gNoCallback;
        } else
          return 1;
      }
    } else
      return 1;
  }
  return 0;
}
