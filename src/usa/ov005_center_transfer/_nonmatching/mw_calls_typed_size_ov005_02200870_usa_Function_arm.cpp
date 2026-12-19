/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define Transfer_GetEvent target_0202655c
#define ShowWifiError target_02200164
#define Transfer_HasEvent target_02026544
#define Transfer_HasReportedError target_020264d8
#define ShowWindowText target_021fcb2c
#define SetCenterStep target_021fc004
#define IsInStore target_021ea9f4
#define SaveWifiUserData target_021fc5f8
#define Transfer_IsLevelBusy target_0202644c
#define gMessageBank target_021a2760
#define CanRunStep target_021fc1d8
#define GetTransferHolder target_020263b8
#define IsWindowClosed target_02202b90
#define IsWindowOpen target_02202b54
#define Transfer_GetEventNotice target_02026568
#define Transfer_GetHeadEventGroup target_02026574
#define CloseWindowOnWifiError target_022004ac
#define ShowRequestFailed target_02200344
#define InitTransferConfig target_02020b98
#define InitCenterTransferConfig target_021e0bbc
#define Transfer_Init target_020263f0
#define Transfer_OpenConnectDialogue target_0202646c
#define Transfer_OpenDisconnectDialogue target_0202647c
#define GetMessageString target_0200c3cc
#define ShowPromptSingleA target_02038514
#define ShowPromptChoice2 target_02038290
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define Transfer_AnswerEvent target_02026584
#define Transfer_GetErrorState target_02026504
#define IsFatalWifiError target_02200328
#define Transfer_IsOffline target_0202649c
#define Transfer_Release target_02026418
#define Transfer_IsOnline target_0202648c
#define ClearWifiErrors target_022003f0
#define RunWifiDialogue_data_02205090 target_02205090
#define RunWifiDialogue_data_02205088 target_02205088
#define RunWifiDialogue_data_02205068 target_02205068
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep30ResumeWifiDialogue RunWifiDialogue_data_02205090
#define gStep29ResumeWifiDialogue RunWifiDialogue_data_02205088
#define gStep25ResumeWifiDialogue RunWifiDialogue_data_02205068
typedef unsigned char u8;
typedef int s32;
extern "C" {
extern SceneCallback gCenterSteps[];
extern CenterWork *gCenterWork;
extern SceneCallback gStep30ResumeWifiDialogue, gStep29ResumeWifiDialogue, gStep25ResumeWifiDialogue, gNoCallback;
extern u8 gMessageBank[];
int CanRunStep(CenterScene *);
u8 *GetTransferHolder(void);
int IsWindowClosed(CenterScene *);
int IsWindowOpen(CenterScene *);
int Transfer_HasEvent(u8 *worker);          /* an event is waiting */
int Transfer_GetEvent(u8 *worker);         /* its kind, enum TransferEvent */
int Transfer_GetEventNotice(u8 *worker);         /* its value, enum TransferNotice */
int Transfer_GetHeadEventGroup(u8 *worker); /* enum TransferEventGroup */
int CloseWindowOnWifiError(CenterScene *, int, int);
int Transfer_HasReportedError(u8 *worker);
void ShowWifiError(CenterScene *, SceneCallback);
void ShowRequestFailed(CenterScene *, SceneCallback);
void InitTransferConfig(void *);
void InitCenterTransferConfig(void *);
void Transfer_Init(u8 *worker, void *config, TransferUserData *, TransferFriend *, int, int);
void Transfer_OpenConnectDialogue(u8 *worker);   /* starts the dialogue to go online */
void Transfer_OpenDisconnectDialogue(u8 *worker, int atOnce); /* ... to go offline */
u8 *GetMessageString(void *, int);
void ShowWindowText(CenterScene *, u8 *text, void *, BgLayer *);
void ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback);
void ShowPromptChoice2(CenterScene *, int, SceneCallback, SceneCallback, SceneCallback, SceneCallback, SceneCallback,
                       SceneCallback);
int IsInStore(CenterScene *);
void ShowPromptPlain(CenterScene *, void *, SceneCallback);
void SetCenterStep(CenterScene *, int, SceneCallback);
void PlaySoundEffect(void *, int);
int SaveWifiUserData(CenterScene *, int);
void Transfer_AnswerEvent(u8 *worker, int answer);
int Transfer_GetErrorState(u8 *worker);     /* statusErrorState */
int IsFatalWifiError(int);
int Transfer_IsOffline(u8 *worker);     /* statusIdle: offline */
int Transfer_IsLevelBusy(u8 *worker);     /* statusLevelBusy */
// Wrapper tail-calls 0x0202178c; the comparer treats r2 as read, and retail
// leaves 0 there (the null callback's second word), so pass it explicitly.
void Transfer_Release(u8 *worker, int, int); /* shuts the worker down */
int Transfer_IsOnline(u8 *worker);     /* statusSessionReady: online */
void ClearWifiErrors(CenterScene *);
}
typedef void (*Fn)(u8 *);
#define CONTROL_CALLBACK(p, entry) \
  ((p).function = gCenterSteps[entry].function, (p).adjust = gCenterSteps[entry].adjust - SCENE_CALLBACK_ADJUST)
#define SET(a, b) ((a).function = (b).function, (a).adjust = (b).adjust)
#define TEXT(id) GetMessageString(gMessageBank, (id))

/* RunWifiDialogue, the step of connecting to Nintendo WFC and disconnecting
 * from it (StartWifiDialogue). It first tells the worker what to do, then
 * shows the events the worker raises (enum TransferEvent) one after another: a
 * notice with OK, a question with yes and no, or a progress window
 * ("Connecting to Nintendo Wi-Fi Connection..."). Each answer goes back to the
 * worker and this step goes on. "The user data changed" is answered by writing
 * it to the card. When no event is left and the worker has reached its goal,
 * onOnline or onOffline runs. Errors are shown with ShowWifiError. */
extern "C" void ov005_02200870_usa_Function(CenterScene *scene) {
  u8 *worker;
  int message, state, saved, done;
  SceneCallback next, p, q;
  if (CanRunStep(scene) == 0)
    return;
  worker = GetTransferHolder();
  if (IsWindowClosed(scene) == 0) {
    /* a window is open: when an error comes up, show it once that closes */
    if (IsWindowOpen(scene) != 0 && Transfer_HasEvent(worker) != 0 &&
        CloseWindowOnWifiError(scene, 0, 0) != 0) {
      CONTROL_CALLBACK(p, 31); /* ShowWifiDialogueError */
      scene->base.onClose.function = p.function;
      scene->base.onClose.adjust = p.adjust;
    }
    return;
  }
  if (CENTER_WIFI->connectState != CENTER_CONNECT_RUNNING && Transfer_HasEvent(worker) == 0) {
    if (Transfer_HasReportedError(worker) != 0) {
      ShowWifiError(scene, gStep30ResumeWifiDialogue);
      return;
    }
    if (CENTER_WIFI->failed != 0) {
      ShowRequestFailed(scene, gStep29ResumeWifiDialogue);
      return;
    }
  }
  state = CENTER_WIFI->connectState;
  if (state == CENTER_CONNECT_ONLINE) {
    TransferConfig config;
    InitTransferConfig(&config);
    InitCenterTransferConfig(&config);
    Transfer_Init(worker, &config, &CENTER_WIFI->userData, CENTER_WIFI->friends, CENTER_FRIENDS, 0);
    Transfer_OpenConnectDialogue(worker);
    CENTER_WIFI->connectState = CENTER_CONNECT_RUNNING;
    return;
  }
  if (state == CENTER_CONNECT_OFFLINE || state == CENTER_CONNECT_OFFLINE_NOW) {
    Transfer_OpenDisconnectDialogue(worker, state == CENTER_CONNECT_OFFLINE_NOW);
    CENTER_WIFI->connectState = CENTER_CONNECT_RUNNING;
    return;
  }
  message = 0;
  if (Transfer_HasEvent(worker) != 0) {
    if (Transfer_GetEvent(worker) == TRANSFER_EVENT_NOTICE)
      message = Transfer_GetEventNotice(worker) + TRANSFER_NOTICE_MESSAGE;
    else if (Transfer_GetEvent(worker) == TRANSFER_EVENT_CODE_CHANGED)
      message = CENTER_MESSAGE(0x6e);
    switch (Transfer_GetHeadEventGroup(worker)) {
    case TRANSFER_GROUP_OK:
      ShowWindowText(scene, TEXT(message), &scene->control28610, &scene->baseWindow1);
      CONTROL_CALLBACK(p, 28); /* AnswerWifiOk */
      ShowPromptSingleA(scene, p, gNoCallback);
      break;
    case TRANSFER_GROUP_YES_NO:
      ShowWindowText(scene, TEXT(message), &scene->control28610, &scene->baseWindow1);
      CONTROL_CALLBACK(p, 131); /* AnswerWifiYes */
      CONTROL_CALLBACK(q, 26); /* AnswerWifiNo */
      ShowPromptChoice2(scene, 0, p, q, gNoCallback, gNoCallback,
                      gNoCallback, gNoCallback);
      break;
    case TRANSFER_GROUP_PROGRESS:
      if (Transfer_GetEvent(worker) == TRANSFER_EVENT_NOTICE) {
        MenuSprite *box = IsInStore(scene) != 0 ? &scene->movingBoxB : &scene->movingBox;
        ShowWindowText(scene, TEXT(message), box, &scene->baseWindow1);
        ShowPromptPlain(scene,
                        IsInStore(scene) != 0 ? &scene->movingBoxB
                                                   : &scene->movingBox,
                        gNoCallback);
        CONTROL_CALLBACK(p, 22); /* StepWifiProgress */
        SetCenterStep(scene, 1, p);
        scene->timer = 0;
        PlaySoundEffect(scene->soundA, 0x26);
      } else if (Transfer_GetEvent(worker) == TRANSFER_EVENT_SAVE) {
        if (SaveWifiUserData(scene, 0) == 2) {
          Transfer_AnswerEvent(worker, TRANSFER_ANSWER_DONE);
          CONTROL_CALLBACK(p, 125); /* this step again */
          SetCenterStep(scene, 1, p);
        }
      }
      break;
    }
    return;
  }
  SET(next, gNoCallback);
  scene->timer = 0;
  done = 0;
  if (IsFatalWifiError(Transfer_GetErrorState(worker)) != 0) {
    ShowWifiError(scene, gNoCallback);
    return;
  }
  if (Transfer_IsOffline(worker) != 0 && Transfer_IsLevelBusy(worker) == 0) {
    saved = SaveWifiUserData(scene, 0);
    if (saved == 0)
      return;
    if (saved == 2) {
      if (Transfer_HasReportedError(worker) != 0) {
        ShowWifiError(scene, gStep25ResumeWifiDialogue);
        return;
      }
      Transfer_Release(worker, 0, 0);
      done = 1;
      SET(next, CENTER_WIFI->onOffline);
    }
  }
  if (Transfer_IsOnline(worker) != 0 && Transfer_IsLevelBusy(worker) == 0) {
    done = 1;
    SET(next, CENTER_WIFI->onOnline);
  }
  if (done == 0)
    return;
  if (Transfer_HasReportedError(worker) != 0)
    ClearWifiErrors(scene);
  SetCenterStep(scene, 0, gNoCallback);
  scene->root.flags &= ~SCENE_CONTROL_LOCKED;
  if (next.function != 0) {
    /* calls the member pointer `next` on the scene */
    u8 *receiver = (u8 *)scene + (next.adjust >> 1);
    Fn f;
    if (next.adjust & 1)
      f = *(Fn *)(*(u8 **)receiver + next.function);
    else
      f = (Fn)next.function;
    f(receiver);
  }
}
