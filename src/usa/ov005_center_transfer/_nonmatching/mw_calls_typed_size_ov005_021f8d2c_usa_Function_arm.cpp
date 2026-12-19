/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFooterButton target_0220185c
#define SetBoardScreen target_021fa784
#define SetOkFollowsKeyboard target_021f8598
#define SetControlVisibility target_0200ea20
#define GetTransferHolder target_020263b8
#define GetMessageString target_0200c3cc
#define ShowHint target_021fc71c
#define Transfer_GetFriendCode target_02026614
#define FormatFriendCodeText target_021decc0
#define LayoutKeyboard target_0203b250
#define OpenCenterKeyboard target_02202bcc
#define gMessageBank target_021a2760
#define RunFriendCodePage_data_022053a8 target_022053a8
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep129RunFriendListPage RunFriendCodePage_data_022053a8
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
extern "C" int GetTransferHolder(void);
extern "C" int GetMessageString(void *, int);
extern "C" void ShowHint(void *, int, int);
extern "C" void SetFooterButton(void *, int button, int shown, int atOnce);
extern "C" u64 Transfer_GetFriendCode(int worker, int friendIndex, u8 *, int);
extern "C" void SetBoardScreen(void *, int, int, int);
extern "C" void FormatFriendCodeText(u8 *, u32 low, u32 high, int);
extern "C" void LayoutKeyboard(Keyboard *, int layout, int cells, int x, int y);
extern "C" void OpenCenterKeyboard(void *, u8 *text, int, int onOk, int, int onCancel, int okShown, int okHidden);
extern "C" void SetOkFollowsKeyboard(void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" u8 gMessageBank[];
extern "C" SceneCallback gCenterSteps[];
extern "C" SceneCallback gStep129RunFriendListPage;
extern "C" int gCenterFriendPage;
extern "C" int gCenterFriendRow;
extern "C" CenterWork *gCenterWork;

/* Page (RunFriendCodePage): typing a friend code ("What's the friend code?")
 * on the number keyboard, 12 digits in groups of four. It starts with the
 * friend's code if one is known. OK leads to AcceptFriendCode; Back returns
 * to the name. */
extern "C" void ov005_021f8d2c_usa_Function(CenterScene *scene, int show, int first,
                                             int prepare) {
  if (prepare != 0)
    return;
  int worker = GetTransferHolder();
  if (show) {
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x13)), 0);
    scene->footerCallbacks[CENTER_BUTTON_BACK].function = gCenterSteps[134] /* CancelFriendCode */.function;
    scene->footerCallbacks[CENTER_BUTTON_BACK].adjust = gCenterSteps[134].adjust;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_OK].function = gCenterSteps[133] /* AcceptFriendCode */.function;
    scene->footerCallbacks[CENTER_BUTTON_OK].adjust = gCenterSteps[133].adjust;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    scene->footerButtons[CENTER_BUTTON_BACK].flags |= SCENE_CONTROL_LOCKED;
    scene->footerButtons[CENTER_BUTTON_OK].flags |= SCENE_CONTROL_LOCKED;
    // Several callees save r3 on entry, so its leftover value is compared.
    int left = 0;
    if (first) {
      CenterWifiWork *work = CENTER_WIFI;
      work->typedCodeWords[0] = 0;
      work->typedCodeWords[1] = 0;
      int row = gCenterFriendRow;
      int friendIndex = row + gCenterFriendPage * CENTER_FRIEND_PAGE;
      left = row;
      if (((u8 *)work)[friendIndex + 0x69a] != 0) { /* friendUsed */
        // The conversion also sees the scratch registers left by the test.
        u64 code = Transfer_GetFriendCode(worker, friendIndex, (u8 *)work, row);
        CENTER_WIFI->typedCodeWords[0] = (u32)code;
        CENTER_WIFI->typedCodeWords[1] = (u32)(code >> 32);
      }
    }
    SetBoardScreen(scene, CENTER_LAYOUT_CODE, 0, left);
    u8 digits[0x28];
    CenterWifiWork *work = CENTER_WIFI;
    u32 high = work->typedCodeWords[1], low = work->typedCodeWords[0];
    if (high == 0 && low == 0)
      digits[0] = 0;
    else
      FormatFriendCodeText(digits, low, high, 0);
    LayoutKeyboard(scene->keyboard, KEYBOARD_LAYOUT_NUMBERS, 0xc, 0x18, 0x50);
    work = CENTER_WIFI;
    high = work->typedCodeWords[1];
    low = work->typedCodeWords[0];
    int hasCode = (high != 0 || low != 0);
    int noCode = (high == 0 && low == 0);
    OpenCenterKeyboard(scene, digits, gCenterSteps[342] /* AcceptFriendCode */.function,
                    gCenterSteps[342].adjust - SCENE_CALLBACK_ADJUST,
                    gCenterSteps[340] /* CancelFriendCode */.function,
                    gCenterSteps[340].adjust - SCENE_CALLBACK_ADJUST, hasCode, noCode);
    SetOkFollowsKeyboard(scene, 1);
    scene->onPageShown.function = gCenterSteps[19] /* ShowFriendCodeKeys */.function;
    scene->onPageShown.adjust = gCenterSteps[19].adjust;
  } else {
    SetOkFollowsKeyboard(scene, 0);
    scene->footerButtons[CENTER_BUTTON_BACK].flags &= ~SCENE_CONTROL_LOCKED;
    scene->footerButtons[CENTER_BUTTON_OK].flags &= ~SCENE_CONTROL_LOCKED;
    if (!first) {
      SetControlVisibility(scene->keyboard, 0);
      // nextPage == gStep129RunFriendListPage, the friend roster, written out as the comparison of
      // two member pointers.
      int function = scene->nextPage.function;
      int adjust = scene->nextPage.adjust;
      int otherPage = 1;
      if (function == gCenterSteps[129] /* RunFriendListPage */.function) {
        int differs = 0;
        if (adjust != gStep129RunFriendListPage.adjust) {
          if (scene->nextPage.function != 0)
            differs = 1;
        }
        if (differs == 0)
          otherPage = 0;
      }
      if (!otherPage) {
        SetBoardScreen(scene, CENTER_LAYOUT_FRIENDS, adjust, 0);
        SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
      } else {
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
      }
    }
  }
  SetControlVisibility(&scene->cards[CENTER_CARD_CLIP], show == 0);
}
