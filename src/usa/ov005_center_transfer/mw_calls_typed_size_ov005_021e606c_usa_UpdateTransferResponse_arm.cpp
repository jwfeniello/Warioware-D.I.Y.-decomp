/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WatchPartnerAtShelf ov005_021e606c_usa_UpdateTransferResponse
#define IsAnimationFinished target_02047940
#define HandlePartnerCommand target_021e69ec
#define StopSoundEffect target_02005bb0
#define IsScreenShown target_0220286c
#define ReadPartnerCommand target_021e5a34
#define IsWindowOpen target_02202b54
#define CancelPromptWindow target_020387d4
#define PressPromptChoiceSecond target_020360ac
/* NAMES END */
#include "wwdiy/center_calls.h"
struct ControlFlags {
  unsigned char low : 3;
  unsigned char visible : 1;
};
extern "C" {
int IsAnimationFinished(void *motion);
void HandlePartnerCommand(CenterScene *);
}

/* Step on the exchange shelf: the partner's command can come at any time.
 * While a prompt window is open it has to close first: the player's own
 * question is answered "No" for him after 60 frames, and when his own
 * command is already on its way the window closes because the partner was
 * "just one step ahead" (unless this DS is the host, whose command wins). */
extern "C" void WatchPartnerAtShelf(CenterScene *scene) {
  if (!IsScreenShown(scene))
    return;
  int index = scene->sending ? CENTER_BUTTON_SEND : CENTER_BUTTON_REQUEST;
  unsigned char *button = (unsigned char *)scene->footerButtons + index * 0x170;
  if (*(int *)(button + 0x24) > 0 && !IsAnimationFinished(button + 0x24)) /* the button still moves */
    return;
  if (((ControlFlags *)&scene->base.promptList.flags)->visible) {
    unsigned char command = ReadPartnerCommand(scene->link, 0);
    if (!IsWindowOpen(scene) || scene->partnerWasFirst)
      return;
    if (scene->requestOpen) {
      if ((unsigned)(command - CENTER_LINK_SEND) <= CENTER_LINK_REQUEST - CENTER_LINK_SEND) {
        if (scene->isHost && scene->requestOpen)
          goto end;
        if (scene->timer < 60)
          return;
        CancelPromptWindow(scene);
        scene->partnerWasFirst = 1;
        scene->partnerCommand = command;
        StopSoundEffect(scene->soundA, CENTER_SOUND_STOP_FRAMES);
        return;
      }
    } else {
      if ((unsigned)(command - CENTER_LINK_SEND) > CENTER_LINK_REQUEST - CENTER_LINK_SEND || scene->timer < 60)
        return;
      PressPromptChoiceSecond(scene);
      StopSoundEffect(scene->soundA, CENTER_SOUND_STOP_FRAMES);
      scene->root.flags |= SCENE_CONTROL_LOCKED;
      return;
    }
  }
end:
  HandlePartnerCommand(scene);
}
