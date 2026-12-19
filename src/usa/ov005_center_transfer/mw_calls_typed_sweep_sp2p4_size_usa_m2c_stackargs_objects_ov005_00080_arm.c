/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPartnerList ov005_021e527c_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define DrawCenteredBoardText target_021fc768
#define OpenPartnerSearch target_021fd338
#define SetFooterButton target_0220185c
#define SetBoardScreen target_021fa784
#define SetSignalShown target_02201bec
#define SetSelectionMarkShape target_022025a8
#define CloseLink target_021ff514
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReturnToConnectMenuByButton gCenterSteps2[37]  /* 021e53e0 */
#define kOpenTransferSessionPrompt gCenterSteps2[36]  /* 021fd874 */
#define kStartCatalogSwap gCenterSteps2[35]  /* 021e5400 */
#define kCompleteCatalogSwap gCenterSteps2[34]  /* 021e5570 */
#define kReturnToConnectMenu gCenterSteps[233]  /* 021e525c */
void DrawCenteredBoardText(CenterScene *scene, const char *text);
/* ShowPartnerSearch (0x021fd338), probably: the worker's speech, the label
 * of the host's bar, the question, the refusal, a message or -1, the one of
 * the waiting window; then what runs once connected, at the end, and when
 * the search is given up. */
void OpenPartnerSearch(CenterScene *scene, int speech, int hostLabel, int question, int refused,
                             int unused, int waiting, unsigned char catalogs, SceneCallback onConnected,
                             SceneCallback onDone, SceneCallback onCancel);

/* Page: the list of partners. "Let's start by exchanging catalogs! Select a
 * partner to exchange with.": up to three names and "Be the Host". */
void ShowPartnerList(CenterScene *scene, int show, int enter, int moving) {
    if (moving == 0) {
        if (show != 0) {
            SetSignalShown(scene, 1, 0);
            scene->footerCallbacks[CENTER_BUTTON_BACK] = kReturnToConnectMenuByButton;
            SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
            scene->footerCallbacks[CENTER_BUTTON_OK] = kOpenTransferSessionPrompt;
            SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
            OpenPartnerSearch(scene, CENTER_MESSAGE(0x10), CENTER_MESSAGE(0x9F), CENTER_MESSAGE(0x4F),
                                    CENTER_MESSAGE(0x51), -1, CENTER_MESSAGE(0x50), 1, kStartCatalogSwap,
                                    kCompleteCatalogSwap, kReturnToConnectMenu);
            if (enter != 0) {
                SetBoardScreen(scene, 4U);
            }
        } else if (enter == 0) {
            SetSelectionMarkShape(scene, 0U);
            SetBoardScreen(scene, 2U);
            DrawCenteredBoardText(scene, 0);
            CloseLink(scene, 0);
        }
        SetControlVisibility(&scene->friendChoiceList, show);
    }
}
