#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
typedef unsigned long long u64;

struct Two { u8 a; u8 b; };

/* The page's routines as the member functions of the scene that they are; its
 * control base (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
typedef void (CenterControl::*ControlStep)();
struct CenterSteps : CenterBase, CenterControl {
    void SelectFriendRow();
    void PressRosterTab();
    void PressFriendRosterBack();
};
typedef void (CenterSteps::*PageStep)();

extern "C" CenterWork *gCenterWork;
extern "C" int gCenterFriendPage;
extern "C" int gCenterFriendRow;
extern "C" u8 gCenterUserDataChanged;
extern "C" u8 gMessageBank[];
extern "C" u8 gPlayerName[];   /* gSaveManager.record.playerName */
extern "C" void HandleTextColorModeTag(void);

extern "C" void *GetTransferHolder(void);
extern "C" void DrawBoardHeading(CenterScene *);
extern "C" void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
extern "C" void SetSelectionMarkShape(CenterScene *, int);
extern "C" void InitTransferConfig(void *config);
extern "C" void InitCenterTransferConfig(void *config);
extern "C" void Transfer_Init(void *worker, void *config, void *userData,
                                                void *friends, int friendCount, int manual);
extern "C" u8 Transfer_IsUserDataDirty(void *worker);
extern "C" void SaveFriendRoster(CenterScene *);
extern "C" void SetControlVisibility(void *, int);
extern "C" void ShowTopNoticeSprites(CenterScene *, int);
extern "C" void CopyFriendFlags(CenterScene *);
extern "C" void SetBoardScreen(CenterScene *, int);
extern "C" void SetTopScreen(CenterScene *, int);
extern "C" void LayOutFriendList(CenterScene *, ControlStep pressTab, ControlStep pressRow, int wide);
extern "C" u64 Transfer_GetOwnFriendCode(void *worker);
extern "C" void SetMessageArg(void *, int, void *);
extern "C" void *GetMessageString(void *, unsigned int id);
extern "C" void ExpandTextMarkers(void *, void *);
/* The width and height of a text. */
struct Extent { unsigned int width, height; };
extern "C" Extent MeasureCanvasText(void *, unsigned int text);
extern "C" void DrawCenteredTaggedText(void *, int x, int y, int color, unsigned int text, void (*tags)(void), int);
extern "C" void MemClear(void *, int);
extern "C" void FormatFriendCodeText(void *text, unsigned int low, unsigned int high);
extern "C" Two NNSi_G2dGetTextDirection(const void *);
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(void *, int x, int y, int color, void *, void (*tags)(void), int, Two);
extern "C" void QueueCanvasToVram(void *, int target, int offset);
extern "C" void Transfer_Release(void *worker);
extern "C" void UnselectFriendPages(CenterScene *);
extern "C" void UnselectFriendRows(CenterScene *);
extern "C" int SelectFriendPage(CenterScene *, void *tab, int roster);
extern "C" void ShowFriendButtons(CenterScene *);
extern "C" void FinishSpriteImageAnimation(void *);
extern "C" void HideSelectionMarks(CenterScene *);
extern "C" void SelectFriendRow(CenterScene *, void *row);

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps). Each literal of this page has a function here; the array
 * stands for the literals of the functions before it. */
#pragma always_inline on
static int sOtherLiterals1[154][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep SelectFriendRowStep() { return &CenterSteps::SelectFriendRow; }
static inline PageStep PressRosterTabStep() { return &CenterSteps::PressRosterTab; }
static inline PageStep PressFriendRosterBackStep() { return &CenterSteps::PressFriendRosterBack; }
/* The cast through void * keeps the array's address apart from the element's
 * offset; the plain &scene->noticeSprites[1] compiles differently. */
#define CODE_BOXES(scene) (&((MenuSprite *)(void *)(scene)->noticeSprites)[1])
#define FOOTER_STEP(scene, button) (*(PageStep *)&(scene)->footerCallbacks[button])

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
    worker = GetTransferHolder();
    if (show != 0) {
        u8 config[0x70];               /* TransferConfig */
        signed char digits[40];        /* 12 digits of three bytes */
        volatile unsigned int size[2];
        signed char digitText[4];
        Extent extent;
        u64 friendCode;
        unsigned int low, high;
        int i;
        scene->heading = 8;
        DrawBoardHeading(scene);
        FOOTER_STEP(scene, CENTER_BUTTON_BACK) = PressFriendRosterBackStep();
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
            Transfer_Init(worker, config, work->userData, work->friends, CENTER_FRIENDS, 1);
            gCenterUserDataChanged = Transfer_IsUserDataDirty(worker);
        } else {
            SaveFriendRoster(scene);
        }
        SetControlVisibility(&scene->noticeList, 1);
        ShowTopNoticeSprites(scene, 0);
        SetControlVisibility(&scene->noticeSprites[0], 1);
        SetControlVisibility(CODE_BOXES(scene), 1);
        CopyFriendFlags(scene);
        if (first != 0)
            SetBoardScreen(scene, CENTER_LAYOUT_PAPER3);
        SetTopScreen(scene, 0);
        LayOutFriendList(scene, (ControlStep)PressRosterTabStep(), (ControlStep)SelectFriendRowStep(), 1);
        friendCode = Transfer_GetOwnFriendCode(worker);
        low = (unsigned int)friendCode;
        high = (unsigned int)(friendCode >> 32);
        CENTER_CANVAS_METHODS(&scene->text28B88.charCanvas)->clear(&scene->text28B88.charCanvas, 2);
        if (friendCode != 0) {
            for (i = 0; i < 3; i++)
                CENTER_CANVAS_METHODS(&scene->text28B88.charCanvas)
                    ->clearArea(&scene->text28B88.charCanvas, 0, i * 0x48, 0x18, 0x40, 0x10);
        }
        SetMessageArg(&scene->textBuffer, 0, gPlayerName);
        ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0xA1)));
        {
            extent = MeasureCanvasText(&scene->text28B88.textCanvas, (unsigned int)scene->textBuffer.text);
            size[1] = extent.height;
            size[0] = extent.width;
        }
        DrawCenteredTaggedText(&scene->text28B88.textCanvas, 0x68, 0xf - (int)extent.height / 2, 1,
                               (unsigned int)scene->textBuffer.text, HandleTextColorModeTag, 0);
        if (friendCode != 0) {
            MenuSprite *boxes = CODE_BOXES(scene);
            int x, y;
            MemClear(digitText, 4);
            x = boxes->x - 0x85;
            y = boxes->y - 0x34;
            FormatFriendCodeText(digits, low, high);
            for (i = 0; i < 12; i++) {
                int j;
                if (i % 4 == 0)
                    x += 8;
                for (j = 0; j < 3; j++)
                    digitText[j] = digits[i * 3 + j];
                NNSi_G2dTextCanvasDrawTaggedText(&scene->text28B88.textCanvas, x, y, 1, digitText,
                                                 HandleTextColorModeTag, 0,
                                                 NNSi_G2dGetTextDirection(scene->text28B88.textCanvas.font));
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
            Transfer_Release(worker);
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
        int page = gCenterFriendPage;
        int row = gCenterFriendRow;
        u8 *tab;
        gCenterFriendPage = -1;
        gCenterFriendRow = -1;
        if (page < 0)
            page = 0;
        tab = (u8 *)scene->friendPageTabs + page * sizeof(MenuSprite);
        if (SelectFriendPage(scene, tab, 1) != 0)
            ShowFriendButtons(scene);
        FinishSpriteImageAnimation(tab + 0xc8);
        if (first == 0 && row >= 0) {
            gCenterFriendRow = -1;
            HideSelectionMarks(scene);
            SelectFriendRow(scene, (u8 *)scene->friendRows + row * sizeof(MenuSprite));
        }
    }
}
