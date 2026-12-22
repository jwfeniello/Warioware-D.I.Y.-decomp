#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
/* Member pointers of the scene converted to its control, the receiver. */
struct Header {
  char prefix[0x38];
};
struct Base {
  int field;
};
struct Scene : Header, Base {};
typedef void (Scene::*SceneAction)();
typedef void (Base::*BaseAction)();
extern "C" SceneAction gCenterSteps[];
extern "C" void WatchLink(void *, int watch, int needPartner, SceneAction onLost),
    ShowPromptPlain(void *, void *, BaseAction onClose);

/* Both accepted: opens the exchange's window (startText), which runs
 * onExchanged when it closes, and calls onPartner to start the exchange. */
extern "C" void JoinStartExchange(CenterScene *scene) {
  WatchLink(scene, 1, 1, gCenterSteps[496] /* CancelPartnerSearch */);
  MenuSprite *box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  int text = GetMessageString(gMessageBank, scene->startText);
  ShowWindowText(scene, text, box, &scene->baseWindow1);

  ShowPromptPlain(scene, (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox),
                  static_cast<BaseAction>(*(SceneAction *)&scene->onExchanged));
  (((Scene *)scene)->*(*(SceneAction *)&scene->onPartner))();
  PlaySoundEffect(scene->soundA, 38);
}
