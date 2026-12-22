#include "wwdiy/center.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
int * GetTransferHolder();
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepShowChallengeShelf;
extern int gMessageBank;
extern CenterWork *gCenterWork;
char * GetMessageString();
void SetControlVisibility();
void DrawNoticePage();
void LoadStoreGraphics();
void ChangePageFromStore();
void ShowChallengePage();
void ShowHint();
void HideFooterButtons();
void StartCenterFadeIn();
void ShowTopNotice();

/* "Enter" on the challenge's page, behind the dark screen: the
 * "[Challenge Entry Notice]" (0x07009d) in two pages (0x07009b, 0x07009c)
 * that must be read first. */
void OpenChallengeNotice(CenterScene *scene) {
    StartCenterFadeIn(scene, gNoCallback);
    ShowHint(scene, GetMessageString(&gMessageBank, CENTER_MESSAGE(0x0A)), 0);
    HideFooterButtons(scene);
    SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
    SetFooterButton(scene, CENTER_BUTTON_STORE_STAMP_OK, 1, 1);
    scene->footerCallbacks[CENTER_BUTTON_STORE_BACK] = gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_NOTICE_BACK];
    scene->footerCallbacks[CENTER_BUTTON_STORE_STAMP_OK] = gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_NOTICE_NEXT];
    scene->noticePage = 0;
    SetFooterButton(scene, CENTER_BUTTON_STORE_NEXT, 1, 1);
    SetFooterButton(scene, CENTER_BUTTON_STORE_PREVIOUS, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_STORE_STAMP_OK, 0, 1);
    ShowTopNotice(scene, 1, 0);
    DrawNoticePage(scene, CENTER_MESSAGE(0x9D), CENTER_MESSAGE(0x9B));
}

/* "Back" on the notice's first page, behind the dark screen: the
 * challenge's page again. */
void ReturnToChallengeFromNotice(CenterScene *scene) {
    SetControlVisibility(&scene->noticeList, 0);
    LoadStoreGraphics(scene, 1, 0);
    ShowChallengePage(scene, 1, 0, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* "OK" on the notice's last page, behind the dark screen: the shelf to
 * choose a game. */
void OpenChallengeShelf(CenterScene *scene) {
    SetControlVisibility(&scene->noticeList, 0);
    ChangePageFromStore(scene, gCenterStepShowChallengeShelf);
}

/* Request step: uploads the packed game; its file number goes to the
 * contest record. */
void UploadChallengeGame(CenterScene *scene) {
    int *fileId;
    int *worker;
    int size;

    worker = GetTransferHolder();
    size = scene->transferSize;
    fileId = &gCenterWork->store.contestEntry.fileId;
    Transfer_QueueWorkerCommand8((int) worker, scene->transferBuffer, size, 0, fileId);
    scene->deliveryTotal = size;
    scene->requestStep = gCenterSteps[CENTER_STEP_REQUEST_CHALLENGE_ENTRY_WRITE];
}

/* After an error window in the store: ends the running list download as
 * failed and goes on with the shelf. */
void ResumeStoreShelf(CenterScene *scene) {
    SceneCallback step;

    CenterStore *store;

    store = &gCenterWork->store;
    if (store->loading != 0) {
        store->loadFailed = 1;
    }
    step.function = gCenterSteps[CENTER_STEP_UPDATE_STORE_SHELF_3].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_STORE_SHELF_3].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
}
