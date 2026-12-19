/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToExchangeShelf ov005_021e68d8_usa_m2c_bulk_sweep_sp2p4_value_0_s
#define SetFooterButton target_0220185c
#define ReturnToExchangeShelf_data_02205668 target_02205668_a902
#define gNoCallback target_020bfc00_a902
#define ResumeExchangeShelf target_021e6860
#define StartCenterFadeIn target_02202800
#define SetPage target_021fbcd8
#define OpenShelf target_021fcbf4
#define SelectKindTab target_021fce78
#define ShowCaseTurnButton target_02201cac
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback ReturnToExchangeShelf_data_02205668;
extern SceneCallback gNoCallback;
#define kShowBoxChoice ReturnToExchangeShelf_data_02205668  /* 021e5630 */
void ResumeExchangeShelf();

/* After an exchange: back to the box choice when the partner's command came
 * there, else to the shelf with the kind and slot it showed before. */
void ReturnToExchangeShelf(CenterScene *scene) {
    int message;

    StartCenterFadeIn(scene, gNoCallback);
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 1);
    SetFooterButton(scene, CENTER_BUTTON_SEND, 1, 1);
    SetFooterButton(scene, CENTER_BUTTON_REQUEST, 1, 1);
    if (scene->choosingBox != 0) {
        SetPage(scene, kShowBoxChoice, 0);
        return;
    }
    ResumeExchangeShelf(scene);
    OpenShelf(scene, 0, scene->sending, scene->shelfKind, scene->shelfSlot);
    SelectKindTab(scene, scene->previewKind, 0, 0);
    ShowCaseTurnButton(scene, 0, 1);
    if (scene->sending != 0) {
        message = CENTER_MESSAGE(0x0D);
    } else {
        message = CENTER_MESSAGE(0x0E);
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}
