/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWifiError ov005_02200164_usa_ShowMenuStatusDetails
#define gNoCallback target_020bfc00
#define SetMessageArg target_0200c250
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ExpandTextMarkers target_0200c084
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31B4 target_02026514
#define Transfer_GetWord31B0 target_02026504
#define Transfer_GetWord31BC target_02026524
#define IsFatalWifiError target_02200328
#define SetCenterStep target_021fc004
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define snprintf target_020ab05c
#define StopDelivery target_021fb020
#define ClearWifiErrors target_022003f0
#define StopSoundEffect target_02005bb0
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
extern u8 target_02208450[], target_022082b0[];     /* a number format and "" */
int GetMessageString(u8 *, int);
int GetTransferContext_020263b8(), Transfer_GetWord31B4(int worker), /* statusErrorCode */
    Transfer_GetWord31B0(int worker),                                /* statusErrorState */
    Transfer_GetWord31BC(int worker), IsFatalWifiError(int);     /* statusErrorClass */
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
  int worker = GetTransferContext_020263b8();
  SetCenterStep(scene, 0, gNoCallback);
  int code = Transfer_GetWord31B4(worker);
  MenuTextBuffer codeText;
  InitTextStringBuffer(&codeText);
  int fatal = IsFatalWifiError(Transfer_GetWord31B0(worker));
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
      GetMessageString(gMessageBank, TRANSFER_ERROR_MESSAGE + Transfer_GetWord31BC(worker)));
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
