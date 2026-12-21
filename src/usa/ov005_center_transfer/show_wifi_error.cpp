#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
extern u8 target_02208450[], target_022082b0[];     /* a number format and "" */
int GetMessageString(u8 *, int);
int GetTransferHolder(), Transfer_GetErrorCode(int worker), /* statusErrorCode */
    Transfer_GetErrorState(int worker),                                /* statusErrorState */
    Transfer_GetErrorClass(int worker), IsFatalWifiError(int);     /* statusErrorClass */
void SetCenterStep(CenterScene *, int, SceneCallback), InitTextStringBuffer(MenuTextBuffer *),
    FreeTextStringBuffer(MenuTextBuffer *), SetMessageArg(MenuTextBuffer *, int, const u8 *),
    ExpandTextMarkers(MenuTextBuffer *, int), snprintf(u8 *, int, u8 *, ...),
    StopDelivery(CenterScene *), ClearWifiErrors(CenterScene *), StopSoundEffect(u8 *, int),
    ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptPlain(CenterScene *, MenuWidget *, SceneCallback), ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback);
}

/* Shows the error of Nintendo WFC: the message of its class ("Unable to
 * connect to Nintendo Wi-Fi Connection. ...", TRANSFER_ERROR_MESSAGE + 1-14)
 * with "(Error Code: ...)" behind it if there is one. OK clears the worker's
 * errors and runs `onOk`; after a fatal error the window has no button, since
 * the system has to be turned off. */
extern "C" void ShowWifiError(CenterScene *scene, SceneCallback onOk) {
  int worker = GetTransferHolder();
  SetCenterStep(scene, 0, gNoCallback);
  int code = Transfer_GetErrorCode(worker);
  MenuTextBuffer codeText;
  InitTextStringBuffer(&codeText);
  int fatal = IsFatalWifiError(Transfer_GetErrorState(worker));
  if (code) {
    u8 digits[16];
    snprintf(digits, 16, target_02208450, code);
    digits[15] = 0;
    SetMessageArg(&codeText, 6, digits);
    ExpandTextMarkers(&codeText, GetMessageString(gMessageBank, CENTER_MESSAGE(0x6d)));
    SetMessageArg(&scene->textBuffer, 0, (const u8 *)codeText.text);
  } else
    SetMessageArg(&scene->textBuffer, 0, target_022082b0);
  ExpandTextMarkers(
      &scene->textBuffer,
      GetMessageString(gMessageBank, TRANSFER_ERROR_MESSAGE + Transfer_GetErrorClass(worker)));
  int text = (int)scene->textBuffer.text;
  MenuWidget *window = fatal ? 0 : &scene->control28610;
  BgLayer *frame = &scene->baseWindow2;
  ShowWindowText(scene, text, window, frame);
  if (fatal)
    ShowPromptPlain(scene, 0, gNoCallback);
  else {
    SceneCallback onPress = onOk;
    onPress.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onPress, gNoCallback);
  }
  FreeTextStringBuffer(&codeText);
  StopDelivery(scene);
  ClearWifiErrors(scene);
  StopSoundEffect(scene->soundA, 15);
}
