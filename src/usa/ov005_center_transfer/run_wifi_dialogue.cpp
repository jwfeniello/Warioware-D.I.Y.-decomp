#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

/* The scene's steps as the member functions that they are; its control base
 * (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
typedef void (CenterControl::*ControlStep)();
struct CenterSteps : CenterBase, CenterControl {
    void StepWifiProgress();
    void ResumeWifiDialogue();
    void AnswerWifiNo();
    void AnswerWifiOk();
    void ShowWifiDialogueError();
    void RunWifiDialogue();
    void AnswerWifiYes();
};
typedef void (CenterSteps::*PageStep)();

extern "C" {
extern CenterWork *gCenterWork;
extern const ControlStep gNoCallback;
extern u8 gMessageBank[];
int CanRunStep(CenterScene *);
u8 *GetTransferHolder(void);
int IsWindowClosed(CenterScene *);
int IsWindowOpen(CenterScene *);
int Transfer_HasEvent(u8 *worker);          /* an event is waiting */
int Transfer_GetEvent(u8 *worker);          /* its kind, enum TransferEvent */
int Transfer_GetEventNotice(u8 *worker);    /* its value, enum TransferNotice */
int Transfer_GetHeadEventGroup(u8 *worker); /* enum TransferEventGroup */
int CloseWindowOnWifiError(CenterScene *, int, int);
int Transfer_HasReportedError(u8 *worker);
void ShowWifiError(CenterScene *, PageStep);
void ShowRequestFailed(CenterScene *, PageStep);
void InitTransferConfig(void *);
void InitCenterTransferConfig(void *);
void Transfer_Init(u8 *worker, void *config, TransferUserData *, TransferFriend *, int, int);
void Transfer_OpenConnectDialogue(u8 *worker);               /* starts the dialogue to go online */
void Transfer_OpenDisconnectDialogue(u8 *worker, int atOnce); /* ... to go offline */
u8 *GetMessageString(void *, int);
void ShowWindowText(CenterScene *, u8 *text, void *, BgLayer *);
void ShowPromptSingleA(CenterScene *, ControlStep onClose, ControlStep onOpen);
void ShowPromptChoice2(CenterScene *, void *, ControlStep onYes, ControlStep onNo, ControlStep onOpen,
                       ControlStep confirmYes, ControlStep confirmNo);
int IsInStore(CenterScene *);
void ShowPromptPlain(CenterScene *, void *, ControlStep onClose);
void SetCenterStep(CenterScene *, int, ControlStep);
void PlaySoundEffect(void *, int);
int SaveWifiUserData(CenterScene *, int); /* 0 busy, 2 done */
void Transfer_AnswerEvent(u8 *worker, int answer);
int Transfer_GetErrorState(u8 *worker);     /* statusErrorState */
int IsFatalWifiError(int);
int Transfer_IsOffline(u8 *worker);         /* statusIdle: offline */
int Transfer_IsLevelBusy(u8 *worker);       /* statusLevelBusy */
void Transfer_Release(u8 *worker);          /* shuts the worker down */
int Transfer_IsOnline(u8 *worker);          /* statusSessionReady: online */
void ClearWifiErrors(CenterScene *);
}

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps), and this step's are not next to each other in it. Each has
 * a function here, named with its entry's number; the arrays stand for the
 * other functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[22][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep StepWifiProgress22() { return &CenterSteps::StepWifiProgress; }
static int sOtherLiterals2[2][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline PageStep ResumeWifiDialogue25() { return &CenterSteps::ResumeWifiDialogue; }
static inline PageStep AnswerWifiNo26() { return &CenterSteps::AnswerWifiNo; }
static int sOtherLiterals3[1][2] = {1};
static int (*OtherLiterals3())[2] { return sOtherLiterals3; }
static inline PageStep AnswerWifiOk28() { return &CenterSteps::AnswerWifiOk; }
static inline PageStep ResumeWifiDialogue29() { return &CenterSteps::ResumeWifiDialogue; }
static inline PageStep ResumeWifiDialogue30() { return &CenterSteps::ResumeWifiDialogue; }
static inline PageStep ShowWifiDialogueError31() { return &CenterSteps::ShowWifiDialogueError; }
static int sOtherLiterals4[93][2] = {1};
static int (*OtherLiterals4())[2] { return sOtherLiterals4; }
static inline PageStep RunWifiDialogue125() { return &CenterSteps::RunWifiDialogue; }
static int sOtherLiterals5[5][2] = {1};
static int (*OtherLiterals5())[2] { return sOtherLiterals5; }
static inline PageStep AnswerWifiYes131() { return &CenterSteps::AnswerWifiYes; }
#define PAGE_STEP(field) (*(PageStep *)&(field))
#define CONTROL_STEP(field) (*(ControlStep *)&(field))
#define TEXT(id) GetMessageString(gMessageBank, (id))

/* The text box of the progress window: the store has its own. */
static inline MenuSprite *ProgressBox(CenterScene *scene) {
    return IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
}

/* RunWifiDialogue, the step of connecting to Nintendo WFC and disconnecting
 * from it (StartWifiDialogue). It first tells the worker what to do, then
 * shows the events the worker raises (enum TransferEvent) one after another: a
 * notice with OK, a question with yes and no, or a progress window
 * ("Connecting to Nintendo Wi-Fi Connection..."). Each answer goes back to the
 * worker and this step goes on. "The user data changed" is answered by writing
 * it to the card. When no event is left and the worker has reached its goal,
 * onOnline or onOffline runs. Errors are shown with ShowWifiError. */
extern "C" void ov005_02200870_usa_Function(CenterScene *scene) {
    if (!CanRunStep(scene))
        return;
    u8 *worker = GetTransferHolder();
    if (!IsWindowClosed(scene)) {
        /* a window is open: when an error comes up, show it once that closes */
        if (IsWindowOpen(scene) && Transfer_HasEvent(worker) && CloseWindowOnWifiError(scene, 0, 0))
            CONTROL_STEP(scene->base.onClose) = (ControlStep)ShowWifiDialogueError31();
        return;
    }
    if (CENTER_WIFI->connectState != CENTER_CONNECT_RUNNING && !Transfer_HasEvent(worker)) {
        if (Transfer_HasReportedError(worker)) {
            ShowWifiError(scene, ResumeWifiDialogue30());
            return;
        }
        if (CENTER_WIFI->failed) {
            ShowRequestFailed(scene, ResumeWifiDialogue29());
            return;
        }
    }
    switch (CENTER_WIFI->connectState) {
    case CENTER_CONNECT_ONLINE: {
        TransferConfig config;
        InitTransferConfig(&config);
        InitCenterTransferConfig(&config);
        Transfer_Init(worker, &config, &CENTER_WIFI->userData, CENTER_WIFI->friends, CENTER_FRIENDS, 0);
        Transfer_OpenConnectDialogue(worker);
        CENTER_WIFI->connectState = CENTER_CONNECT_RUNNING;
        return;
    }
    case CENTER_CONNECT_OFFLINE:
    case CENTER_CONNECT_OFFLINE_NOW:
        Transfer_OpenDisconnectDialogue(worker, CENTER_WIFI->connectState == CENTER_CONNECT_OFFLINE_NOW);
        CENTER_WIFI->connectState = CENTER_CONNECT_RUNNING;
        return;
    }
    if (Transfer_HasEvent(worker)) {
        int message = 0;
        if (Transfer_GetEvent(worker) == TRANSFER_EVENT_NOTICE)
            message = Transfer_GetEventNotice(worker) + TRANSFER_NOTICE_MESSAGE;
        else if (Transfer_GetEvent(worker) == TRANSFER_EVENT_CODE_CHANGED)
            message = CENTER_MESSAGE(0x6e);
        switch (Transfer_GetHeadEventGroup(worker)) {
        case TRANSFER_GROUP_OK:
            ShowWindowText(scene, TEXT(message), &scene->control28610, &scene->baseWindow1);
            ShowPromptSingleA(scene, (ControlStep)AnswerWifiOk28(), gNoCallback);
            break;
        case TRANSFER_GROUP_YES_NO:
            ShowWindowText(scene, TEXT(message), &scene->control28610, &scene->baseWindow1);
            ShowPromptChoice2(scene, 0, (ControlStep)AnswerWifiYes131(), (ControlStep)AnswerWifiNo26(),
                              gNoCallback, gNoCallback, gNoCallback);
            break;
        case TRANSFER_GROUP_PROGRESS:
            if (Transfer_GetEvent(worker) == TRANSFER_EVENT_NOTICE) {
                ShowWindowText(scene, TEXT(message), ProgressBox(scene), &scene->baseWindow1);
                ShowPromptPlain(scene, ProgressBox(scene), gNoCallback);
                SetCenterStep(scene, 1, (ControlStep)StepWifiProgress22());
                scene->timer = 0;
                PlaySoundEffect(scene->soundA, 0x26);
            } else if (Transfer_GetEvent(worker) == TRANSFER_EVENT_SAVE) {
                switch (SaveWifiUserData(scene, 0)) {
                case 0:
                    return;
                case 1:
                    break;
                case 2:
                    Transfer_AnswerEvent(worker, TRANSFER_ANSWER_DONE);
                    SetCenterStep(scene, 1, (ControlStep)RunWifiDialogue125());
                    break;
                }
            }
            break;
        }
        return;
    }

    PageStep next = PAGE_STEP(gNoCallback);
    int done = 0;
    scene->timer = 0;
    if (IsFatalWifiError(Transfer_GetErrorState(worker))) {
        ShowWifiError(scene, PAGE_STEP(gNoCallback));
        return;
    }
    if (Transfer_IsOffline(worker) && !Transfer_IsLevelBusy(worker)) {
        switch (SaveWifiUserData(scene, 0)) {
        case 0:
            return;
        case 1:
            break;
        case 2:
            if (Transfer_HasReportedError(worker)) {
                ShowWifiError(scene, ResumeWifiDialogue25());
                return;
            }
            Transfer_Release(worker);
            done = 1;
            next = PAGE_STEP(CENTER_WIFI->onOffline);
            break;
        }
    }
    if (Transfer_IsOnline(worker) && !Transfer_IsLevelBusy(worker)) {
        done = 1;
        next = PAGE_STEP(CENTER_WIFI->onOnline);
    }
    if (!done)
        return;
    if (Transfer_HasReportedError(worker))
        ClearWifiErrors(scene);
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    if (next)
        (((CenterSteps *)scene)->*next)();
}
