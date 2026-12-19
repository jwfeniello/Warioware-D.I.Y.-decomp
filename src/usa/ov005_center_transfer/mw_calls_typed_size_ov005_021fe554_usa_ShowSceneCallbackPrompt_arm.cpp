/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcceptPartner ov005_021fe554_usa_ShowSceneCallbackPrompt
#define IsInStore target_021ea9f4
#define gMessageBank target_021a2760
#define WatchLink target_021fff34
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define StartLinkStep target_021fc26c
#define SendLinkCommand target_021ff748
#define AcceptPartner_data_02205130 target_02205130
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep50RunOnPartnerWhenAccepted AcceptPartner_data_02205130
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
    ShowWindowText(void *, int text, void *, void *),
    ShowPromptPlain(void *, void *, BaseAction onClose), PlaySoundEffect(void *, int);
extern "C" int IsInStore(void *), GetMessageString(void *, int);
extern "C" {
extern SceneAction gStep50RunOnPartnerWhenAccepted;
void StartLinkStep(void *, SceneAction), SendLinkCommand(void *, int command);
}

/* Yes to the question about the partner: sends the answer and opens the
 * exchange's window (startText); the exchange starts when the partner has
 * accepted, too. */
extern "C" void AcceptPartner(CenterScene *scene) {
  StartLinkStep(scene, gStep50RunOnPartnerWhenAccepted);
  WatchLink(scene, 1, 1, gCenterSteps[2] /* CancelPartnerSearch */);
  SendLinkCommand(scene, CENTER_LINK_YES);
  MenuSprite *box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
  int text = GetMessageString(gMessageBank, scene->startText);
  ShowWindowText(scene, text, box, &scene->baseWindow1);
  ShowPromptPlain(scene,
                  (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox),
                  static_cast<BaseAction>(*(SceneAction *)&scene->onExchanged));
  PlaySoundEffect(scene->soundA, 38);
}
