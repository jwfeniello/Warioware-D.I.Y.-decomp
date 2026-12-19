/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSendResult ov005_021e7050_usa_ShowMenuTransferResult
#define ShowSendResult_bss_021a59f0 target_021a59f0
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define WriteSaveAndWait target_0202c25c
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kContinueAfterSend gCenterSteps[499]  /* 021e7140 */
extern "C" {
extern unsigned ShowSendResult_bss_021a59f0;           /* SaveRecord.productsSentToFriends of the current save */
extern unsigned char gSaveManagerHigh[], gSaveManager[];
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
