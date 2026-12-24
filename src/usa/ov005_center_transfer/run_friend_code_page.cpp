#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef unsigned long long u64;

extern "C" {
extern u8 gMessageBank[];
extern int gCenterFriendPage, gCenterFriendRow;
extern CenterWork *gCenterWork;
void *GetTransferHolder();
int GetMessageString(void *, int);
void ShowHint(CenterScene *, int text, int);
void SetFooterButton(CenterScene *, int button, int shown, int atOnce);
u64 Transfer_GetFriendCode(void *worker, int friendIndex); /* 0 none yet */
void SetBoardScreen(CenterScene *, int layout);
void FormatFriendCodeText(u8 *text, u64 code);
void LayoutKeyboard(Keyboard *, int layout, int cells, int x, int y);
void SetOkFollowsKeyboard(CenterScene *, int);
void SetControlVisibility(void *, int);
}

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
    void ShowFriendCodeKeys();
    void ShowFriendRoster();
    void AcceptFriendCode();
    void CancelFriendCode();
};
typedef void (CenterSteps::*PageStep)();

extern "C" void OpenCenterKeyboard(CenterScene *, u8 *text, ControlStep onOk, ControlStep onCancel, int okShown,
                                   int okHidden);

/* CenterScene.nextPage. */
struct CenterNextPage {
    PageStep page;
    PageStep GetPage() const { return page; }
};

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps), and this page's are not next to each other in it. Each has
 * a function here; the arrays stand for the other functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[19][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep ShowFriendCodeKeysStep() { return &CenterSteps::ShowFriendCodeKeys; }
static int sOtherLiterals2[109][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline bool OpensRoster(CenterScene *scene) {
    return ((CenterNextPage *)&scene->nextPage)->GetPage() == &CenterSteps::ShowFriendRoster;
}
static int sOtherLiterals3[3][2] = {1};
static int (*OtherLiterals3())[2] { return sOtherLiterals3; }
static inline PageStep PressOkStep() { return &CenterSteps::AcceptFriendCode; }
static inline PageStep PressBackStep() { return &CenterSteps::CancelFriendCode; }
static int sOtherLiterals4[205][2] = {1};
static int (*OtherLiterals4())[2] { return sOtherLiterals4; }
static inline PageStep KeyboardCancelStep() { return &CenterSteps::CancelFriendCode; }
static int sOtherLiterals5[1][2] = {1};
static int (*OtherLiterals5())[2] { return sOtherLiterals5; }
static inline PageStep KeyboardOkStep() { return &CenterSteps::AcceptFriendCode; }
#define PAGE_STEP(field) (*(PageStep *)&(field))

#define FRIEND_CODE_DIGITS 12
#define FRIEND_CODE_KEYS_X 24
#define FRIEND_CODE_KEYS_Y 80

/* Page (RunFriendCodePage): typing a friend code ("What's the friend code?")
 * on the number keyboard, 12 digits in groups of four. It starts with the
 * friend's code if one is known. OK leads to AcceptFriendCode; Back returns
 * to the name. */
extern "C" void ov005_021f8d2c_usa_Function(CenterScene *scene, int show, int first, int prepare) {
    if (prepare != 0)
        return;
    void *worker = GetTransferHolder();
    if (show) {
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x13)), 0);
        PAGE_STEP(scene->footerCallbacks[CENTER_BUTTON_BACK]) = PressBackStep();
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        PAGE_STEP(scene->footerCallbacks[CENTER_BUTTON_OK]) = PressOkStep();
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
        MenuSprite *buttons = scene->footerButtons;
        buttons[CENTER_BUTTON_BACK].flags |= SCENE_CONTROL_LOCKED;
        buttons[CENTER_BUTTON_OK].flags |= SCENE_CONTROL_LOCKED;
        if (first) {
            int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
            CENTER_WIFI->typedCode = 0;
            if (CENTER_WIFI->friendUsed[friendIndex] != 0)
                CENTER_WIFI->typedCode = Transfer_GetFriendCode(worker, friendIndex);
        }
        SetBoardScreen(scene, CENTER_LAYOUT_CODE);
        u8 digits[40];
        if (CENTER_WIFI->typedCode == 0)
            digits[0] = 0;
        else
            FormatFriendCodeText(digits, CENTER_WIFI->typedCode);
        LayoutKeyboard(scene->keyboard, KEYBOARD_LAYOUT_NUMBERS, FRIEND_CODE_DIGITS, FRIEND_CODE_KEYS_X,
                       FRIEND_CODE_KEYS_Y);
        OpenCenterKeyboard(scene, digits, (ControlStep)KeyboardOkStep(), (ControlStep)KeyboardCancelStep(),
                           CENTER_WIFI->typedCode != 0, CENTER_WIFI->typedCode == 0);
        SetOkFollowsKeyboard(scene, 1);
        PAGE_STEP(scene->onPageShown) = ShowFriendCodeKeysStep();
    } else {
        SetOkFollowsKeyboard(scene, 0);
        MenuSprite *buttons = scene->footerButtons;
        buttons[CENTER_BUTTON_BACK].flags &= ~SCENE_CONTROL_LOCKED;
        buttons[CENTER_BUTTON_OK].flags &= ~SCENE_CONTROL_LOCKED;
        if (!first) {
            SetControlVisibility(scene->keyboard, 0);
            if (OpensRoster(scene)) {
                SetBoardScreen(scene, CENTER_LAYOUT_FRIENDS);
                SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
            } else {
                SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
            }
        }
    }
    SetControlVisibility(&scene->cards[CENTER_CARD_CLIP], show == 0);
}
