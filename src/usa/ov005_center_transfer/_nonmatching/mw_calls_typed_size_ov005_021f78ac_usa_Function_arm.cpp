/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFriendRoster ov005_021f78ac_usa_Function
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
#define HandleTextColorModeTag target_0200b8a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawCenteredTaggedText target_0200bea0
#define GetTransferContext_020263b8 target_020263b8
#define DrawBoardHeading target_021fb9c4
#define SetSelectionMarkShape target_022025a8
#define InitTransferConfig target_02020b98
#define InitCenterTransferConfig target_021e0bbc
#define TransferInitializeWorkerStorage target_020263f0
#define Transfer_GetByte31F8 target_02026428
#define SaveFriendRoster target_021f8284
#define ShowTopNoticeSprites target_021fa520
#define CopyFriendFlags target_021ffffc
#define SetBoardScreen target_021fa784
#define SetTopScreen target_021fa5b0
#define LayOutFriendList target_021febdc
#define Transfer_GetField9C target_020265c0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define MeasureCanvasText target_021f7e90
#define MemClear target_020b68d0
#define FormatFriendCodeText target_021decc0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define QueueCanvasToVram target_01ff87cc
#define Transfer_Call0202178c target_02026418
#define UnselectFriendPages target_021fecd8
#define UnselectFriendRows target_021fed1c
#define SelectFriendPage target_021ff318
#define ShowFriendButtons target_021f8304
#define SetAnimationTotalDuration target_0200ac00
#define HideSelectionMarks target_02202574
#define SelectFriendRow target_021f7ecc
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
typedef unsigned long long u64;

struct Two { u8 a; u8 b; };

extern "C" CenterWork *gCenterWork;
extern "C" int gCenterFriendPage;
extern "C" int gCenterFriendRow;
extern "C" u8 gCenterUserDataChanged;
extern "C" u8 gMessageBank[];
extern "C" u8 target_021a2d5f[];   /* gSaveManager.record.playerName */
extern "C" SceneCallback gCenterSteps[];
extern "C" void HandleTextColorModeTag(void);

extern "C" void *GetTransferContext_020263b8(void);
extern "C" void DrawBoardHeading(CenterScene *);
extern "C" void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
extern "C" void SetSelectionMarkShape(CenterScene *, int);
extern "C" void InitTransferConfig(void *config);
extern "C" void InitCenterTransferConfig(void *config);
extern "C" void TransferInitializeWorkerStorage(void *worker, void *config, void *userData,
                                                void *friends, int friendCount, int manual);
extern "C" u8 Transfer_GetByte31F8(void *worker);
extern "C" void SaveFriendRoster(CenterScene *);
extern "C" void SetControlVisibility(void *, int);
extern "C" void ShowTopNoticeSprites(CenterScene *, int);
extern "C" void CopyFriendFlags(CenterScene *);
extern "C" void SetBoardScreen(CenterScene *, int);
extern "C" void SetTopScreen(CenterScene *, int);
extern "C" void LayOutFriendList(CenterScene *, SceneCallback pressTab,
                                                    SceneCallback pressRow, int wide);
extern "C" u64 Transfer_GetField9C(void *worker);
extern "C" void SetMessageArg(void *, int, void *);
extern "C" void *GetMessageString(void *, unsigned int id);
extern "C" void ExpandTextMarkers(void *, void *);
/* The width and height of a text. */
struct Extent { unsigned int width, height; };
extern "C" Extent MeasureCanvasText(void *, unsigned int text);
extern "C" void DrawCenteredTaggedText(void *, int x, int y, int color, unsigned int text, void (*tags)(void), int);
extern "C" void MemClear(void *, int);
extern "C" void FormatFriendCodeText(void *text, unsigned int low, unsigned int high);
extern "C" unsigned int NNSi_G2dGetTextDirection(const void *);
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(void *, int x, int y, int color, void *, void (*tags)(void), int, Two);
extern "C" void QueueCanvasToVram(void *, int target, int offset);
extern "C" void Transfer_Call0202178c(void *worker);
extern "C" void UnselectFriendPages(CenterScene *);
extern "C" void UnselectFriendRows(CenterScene *);
extern "C" int SelectFriendPage(CenterScene *, void *tab, int roster);
extern "C" void ShowFriendButtons(CenterScene *);
extern "C" void SetAnimationTotalDuration(void *);
extern "C" void HideSelectionMarks(CenterScene *);
extern "C" void SelectFriendRow(CenterScene *, void *row);

/* The entries of the step table this page uses. */
#define STEP_PRESS_ROSTER_TAB 155  /* 0x021f7ea8 */
#define STEP_PRESS_ROSTER_ROW 154  /* 0x021f7ecc */
#define STEP_PRESS_ROSTER_BACK 156 /* 0x021f7f50 */

/* Page function: the friend roster (the WFC menu's "friend settings"): the
 * list of friends with the buttons to change, delete and register, and on
 * the top screen "{0}'s Friend Code" (0x0700a1) with the player's own code
 * in groups of four digits, or "(Displayed on connecting to Nintendo WFC.)"
 * (0x0700a0) while there is none. Entering it starts the Wi-Fi worker's
 * storage without its thread (it reads and writes the friend data only). */
extern "C" void ShowFriendRoster(CenterScene *scene, int show, int first, int prepare)
{
    void *worker;
    if (prepare != 0)
        return;
    worker = GetTransferContext_020263b8();
    if (show != 0) {
        u8 config[0x70];               /* TransferConfig */
        signed char digits[40];        /* 12 digits of three bytes */
        volatile unsigned int size[2];
        signed char digitText[4];
        SceneCallback pressTab, pressRow;
        Extent extent;
        Two directionBytes;
        u64 friendCode;
        unsigned int low, high;
        int i;
        scene->heading = 8;
        DrawBoardHeading(scene);
        scene->footerCallbacks[CENTER_BUTTON_BACK].function = gCenterSteps[STEP_PRESS_ROSTER_BACK].function;
        scene->footerCallbacks[CENTER_BUTTON_BACK].adjust = gCenterSteps[STEP_PRESS_ROSTER_BACK].adjust;
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_OK, 0, first);
        SetSelectionMarkShape(scene, 5);
        if (first != 0) {
            CenterWork *work;
            gCenterFriendPage = -1;
            gCenterFriendRow = -1;
            InitTransferConfig(config);
            InitCenterTransferConfig(config);
            work = gCenterWork;
            TransferInitializeWorkerStorage(worker, config, work->userData, work->friends, CENTER_FRIENDS, 1);
            gCenterUserDataChanged = Transfer_GetByte31F8(worker);
        } else {
            SaveFriendRoster(scene);
        }
        SetControlVisibility(&scene->noticeList, 1);
        ShowTopNoticeSprites(scene, 0);
        SetControlVisibility(&scene->noticeSprites[0], 1);
        SetControlVisibility(&scene->noticeSprites[1], 1);
        CopyFriendFlags(scene);
        if (first != 0)
            SetBoardScreen(scene, CENTER_LAYOUT_PAPER3);
        SetTopScreen(scene, 0);
        {
            pressRow.function = gCenterSteps[STEP_PRESS_ROSTER_ROW].function;
            pressTab.function = gCenterSteps[STEP_PRESS_ROSTER_TAB].function;
            pressTab.adjust = gCenterSteps[STEP_PRESS_ROSTER_TAB].adjust - SCENE_CALLBACK_ADJUST;
            pressRow.adjust = gCenterSteps[STEP_PRESS_ROSTER_ROW].adjust - SCENE_CALLBACK_ADJUST;
            LayOutFriendList(scene, pressTab, pressRow, 1);
        }
        friendCode = Transfer_GetField9C(worker);
        low = (unsigned int)friendCode;
        high = (unsigned int)(friendCode >> 32);
        CENTER_CANVAS_METHODS(&scene->text28B88.charCanvas)->clear(&scene->text28B88.charCanvas, 2);
        if (friendCode != 0) {
            for (i = 0; i < 3; i++)
                CENTER_CANVAS_METHODS(&scene->text28B88.charCanvas)
                    ->clearArea(&scene->text28B88.charCanvas, 0, i * 0x48, 0x18, 0x40, 0x10);
        }
        SetMessageArg(&scene->textBuffer, 0, target_021a2d5f);
        ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0xA1)));
        {
            extent = MeasureCanvasText(&scene->text28B88.textCanvas, (unsigned int)scene->textBuffer.text);
            size[1] = extent.height;
            size[0] = extent.width;
        }
        DrawCenteredTaggedText(&scene->text28B88.textCanvas, 0x68, 0xf - (int)size[1] / 2, 1,
                               (unsigned int)scene->textBuffer.text, HandleTextColorModeTag, 0);
        if (friendCode != 0) {
            MenuSprite *boxes = &scene->noticeSprites[1];
            int x, y;
            MemClear(digitText, 4);
            y = boxes->y - 0x34;
            x = boxes->x - 0x85;
            FormatFriendCodeText(digits, low, high);
            for (i = 0; i < 12; i++) {
                int j;
                unsigned int direction;
                if (i % 4 == 0)
                    x += 8;
                for (j = 0; j < 3; j++)
                    digitText[j] = digits[i * 3 + j];
                direction = NNSi_G2dGetTextDirection(scene->text28B88.textCanvas.font);
                directionBytes.a = (u8)direction;
                directionBytes.b = (u8)(direction >> 8);
                NNSi_G2dTextCanvasDrawTaggedText(&scene->text28B88.textCanvas, x, y, 1, digitText,
                                                 HandleTextColorModeTag, 0, directionBytes);
                x += 0x10;
            }
        } else {
            DrawCenteredTaggedText(&scene->text28B88.textCanvas, 0x68, scene->noticeSprites[1].y - 0x34, 1,
                                   (unsigned int)GetMessageString(gMessageBank, CENTER_MESSAGE(0xA0)),
                                   HandleTextColorModeTag, 0);
        }
        QueueCanvasToVram(&scene->text28B88, 0x27, 0x6fc0);
        /* motion + 8, bit 0: slide in (SetMotionReverse) */
        scene->noticeList.motion[8] = (scene->noticeList.motion[8] & ~1) | 1;
    } else {
        if (first == 0) {
            Transfer_Call0202178c(worker);
            SetControlVisibility(&scene->noticeList, 0);
        }
        SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 1);
    }
    SetControlVisibility(&scene->friendList, show);
    SetControlVisibility(&scene->friendPageList, show);
    UnselectFriendPages(scene);
    UnselectFriendRows(scene);
    if (show != 0) {
        int row = gCenterFriendRow;
        int page = gCenterFriendPage;
        u8 *tab;
        gCenterFriendRow = -1;
        gCenterFriendPage = -1;
        if (page < 0)
            page = 0;
        tab = (u8 *)scene->friendPageTabs + page * sizeof(MenuSprite);
        if (SelectFriendPage(scene, tab, 1) != 0)
            ShowFriendButtons(scene);
        SetAnimationTotalDuration(tab + 0xc8);
        if (first == 0 && row >= 0) {
            gCenterFriendRow = -1;
            HideSelectionMarks(scene);
            SelectFriendRow(scene, (u8 *)scene->friendRows + row * sizeof(MenuSprite));
        }
    }
}
