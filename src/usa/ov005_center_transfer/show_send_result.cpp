#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kContinueAfterSend gCenterSteps[499]  /* 021e7140 */
extern "C" {
extern unsigned ShowSendResult_bss_021a59f0;           /* SaveRecord.productsSentToFriends of the current save */
extern unsigned char gSaveManagerHigh[];
}

/* "The product reached its destination!", counted in the save (up to 9999),
 * or "The product was returned." */
extern "C" void ShowSendResult(CenterScene *scene) {
  int message;
  if (scene->accepted) {
    message = CENTER_MESSAGE(0x91);
    {
      unsigned maximum = 9999;
      unsigned *const counter = &ShowSendResult_bss_021a59f0;
      unsigned next;
      next = ++*counter;
      if (next > maximum)
        *counter = maximum;
    }
    gSaveManagerHigh[0xb08] = 1;
    WriteSaveAndWait(gSaveManager);
  } else
    message = CENTER_MESSAGE(0x90);
  ShowWindowText(scene, GetMessageString(gMessageBank, message), &scene->control28610, &scene->baseWindow1);
  SceneCallback onOk = kContinueAfterSend;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
