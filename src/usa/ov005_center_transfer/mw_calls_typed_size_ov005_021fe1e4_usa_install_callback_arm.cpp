/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JoinStartExchange ov005_021fe1e4_usa_install_callback
#define IsInStore target_021ea9f4
#define gMessageBank target_021a2760
#define WatchLink target_021fff34
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/center_exchange.h"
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
extern "C" unsigned char gMessageBank[];
extern "C" void WatchLink(void *, int watch, int needPartner, SceneAction onLost),
    ShowWindowText(void *, int text, void *, void *), ShowPromptPlain(void *, void *, BaseAction onClose),
    PlaySoundEffect(void *, int);
extern "C" int IsInStore(void *), GetMessageString(void *, int);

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
