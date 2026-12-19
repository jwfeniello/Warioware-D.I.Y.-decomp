/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBoxChoice ov005_021e5630_usa_Function
#define SetFooterButton target_0220185c
#define SetSendingBox target_021e5cbc
#define SetControlVisibility target_0200ea20
#define gCenterStepWatchPartnerAtBoxChoice target_02206058
#define gPlayerName target_021a2d5f
#define DrawCatalogOwner target_021fc840
#define QueueCanvasToVram target_01ff87cc
#define ShowBoardLists target_021fb894
#define SetBoardScreen target_021fa784
#define SetTopScreen target_021fa5b0
#define DrawBoardText target_02201974
#define HighlightControl target_02201a5c
#define SetSignalShown target_02201bec
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowCase target_02201e48
#define WatchLink target_021fff34
#define StartLinkStep target_021fc26c
#define CloseLink target_021ff514
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepWatchPartnerAtBoxChoice;
#define kAskEndConnection gCenterSteps2[26]  /* 021e5b30 */
#define kOpenExchangeShelf gCenterSteps2[25]  /* 021e5d38 */
#define kEndConnectionAfterLoss gCenterSteps[229]  /* 021e5b18 */
#define kWatchPartnerAtBoxChoice gCenterStepWatchPartnerAtBoxChoice  /* 021e59a8 */
#pragma always_inline on
extern "C" {
extern const char gPlayerName[];       /* in the save: the player's name */
void DrawCatalogOwner(CenterScene *, const char *title);
void QueueCanvasToVram(void *canvas, int target, int vram);
void ShowBoardLists(CenterScene *, int shown);
void SetSendingBox(CenterScene *, void *box, int sending);
}
typedef void (*ClearMethod)(void *canvas, int color);
/* choiceSprites[0] and [1]; written out because the plain array index
 * compiles to another addition. */
struct SpriteBytes { unsigned char bytes[0x170]; };
#define BOX_SEND ((unsigned char *)scene->choiceSprites)
#define BOX_VIEW ((unsigned char *)&((SpriteBytes *)(scene->choiceSprites))[1])

/* Page: two players are connected. "Do you want to send products or view
 * your partner's catalog?": a box with the player's name and a catalog with
 * the partner's. The box is chosen the first time, afterwards what was
 * chosen last. The step watches for the partner's commands meanwhile. */
extern "C" void ShowBoxChoice(CenterScene *scene, int show, int enter, int moving)
{
    if (moving != 0)
        return;
    if (show != 0) {
        SetSignalShown(scene, 1, 0);
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x11)), 0);
        scene->footerCallbacks[CENTER_BUTTON_BACK] = kAskEndConnection;
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        scene->footerCallbacks[CENTER_BUTTON_OK] = kOpenExchangeShelf;
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 1);
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
        scene->choosingBox = 1;
        scene->saveIdle = 1;
        scene->root.flags &= ~SCENE_CONTROL_LOCKED;
        SetBoardScreen(scene, 0xb);
        DrawCatalogOwner(scene, target_022082b0);
        scene->dimmed = 1;
        scene->brightness = 0;
        if (enter != 0) {
            SetTopScreen(scene, 1);
            ShowCase(scene, 0, 1, 0);
            scene->requestOpen = 0;
            scene->partnerWasFirst = 0;
            scene->tellRequestWasFirst = 0;
        }
        scene->keepShelf = 0;
        /* the names on the box and on the catalog */
        ((ClearMethod *)scene->text28BD8.charCanvas.methods)[1](&scene->text28BD8.charCanvas, 0);
        DrawBoardText(scene, gPlayerName, scene->choiceSprites[0].x - 0x1e,
                               scene->choiceSprites[0].y - 8, 8, 1);
        DrawBoardText(scene, (const char *)scene->partnerName, scene->choiceSprites[1].x - 0x1b,
                               scene->choiceSprites[1].y - 8, 8, 1);
        QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
        WatchLink(scene, 1, 1, kEndConnectionAfterLoss);
        StartLinkStep(scene, kWatchPartnerAtBoxChoice);
    } else {
        scene->choosingBox = 0;
        if (enter == 0) {
            SetBoardScreen(scene, 3);
            SetTopScreen(scene, 1);
            CloseLink(scene, 0);
        }
    }
    ShowBoardLists(scene, (show == 0 && enter == 0) ? 1 : 0);
    if (show != 0)
        SetControlVisibility(&scene->paperList, 1);
    SetControlVisibility(BOX_SEND, show);
    SetControlVisibility(BOX_VIEW, show);
    HighlightControl(scene, BOX_SEND, 0, 1);
    HighlightControl(scene, BOX_VIEW, 0, 1);
    if (show != 0) {
        if (enter != 0)
            scene->sending = 1;
        if (scene->sending != 0) {
            scene->sending = 0;                /* so that the choice below is a change */
            SetSendingBox(scene, BOX_SEND, 1);
        } else {
            scene->sending = 1;
            SetSendingBox(scene, BOX_VIEW, 0);
        }
    }
}
