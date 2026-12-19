/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunFriendNamePage ov005_021f8690_usa_Function
#define SetFooterButton target_0220185c
#define GetMessageString target_0200c3cc
#define Transfer_GetFriendCode target_02026614
#define SetBoardScreen target_021fa784
#define SetOkFollowsKeyboard target_021f8598
#define SetControlVisibility target_0200ea20
#define GetStringLength target_02203820
#define StringReplaceRange target_020b1ab8
#define DrawBoardText target_02201974
#define gMessageBank target_021a2760
#define GetTransferHolder target_020263b8
#define ShowHint target_021fc71c
#define MemCopyAsm target_020956d8
#define MI_CpuFill8 target_0209561c
#define LayoutKeyboard target_0203b250
#define OpenCenterKeyboard target_02202bcc
#define ClearThreeWords target_021e3bf0
#define StringReserve target_020b18dc
#define CallAndReturnNonZero target_020265e0
#define Strlen_020ab40c target_020ab40c
#define GetStringText target_021e3c0c
#define StringDestruct target_020b18b4
#define QueueCanvasToVram target_01ff87cc
#define RunFriendNamePage_data_022084d8 target_022084d8
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

struct Tag {};
struct Pos { int x, y; Pos(int x_, int y_) : x(x_), y(y_) {} };

extern "C" {
int GetTransferHolder(void);
int GetMessageString(void *, int);
void ShowHint(void *, int, int);
void SetFooterButton(void *, int button, int shown, int atOnce);
// Copies a SAVE_NAME_BYTES record; the size and index are still in r2/r3.
void MemCopyAsm(void *, void *, int, int);
void MI_CpuFill8(void *, int, int);
u64 Transfer_GetFriendCode(int worker, int friendIndex); /* the friend code, 0 none yet */
void SetBoardScreen(void *, int);
void LayoutKeyboard(Keyboard *, int layout, int cells, int x, int y);
void OpenCenterKeyboard(void *, u8 *text, Pos onOk, Pos onCancel, int okShown, int okHidden);
void SetOkFollowsKeyboard(void *, int);
void SetControlVisibility(void *, int);
void ClearThreeWords(void *);
void StringReserve(void *, int);
void CallAndReturnNonZero(void *, u32, u32);
int GetStringLength(void *);
int Strlen_020ab40c(const char *);
void StringReplaceRange(void *, int, int, const char *, const char *, Tag);
void *GetStringText(void *);
void DrawBoardText(void *, void *, int x, int y, int flags, int color);
void StringDestruct(void *);
void QueueCanvasToVram(void *, int, int);
extern u8 gMessageBank[];
extern SceneCallback gCenterSteps[];
extern char RunFriendNamePage_data_022084d8[];   /* the separator between groups of four digits */
extern int gCenterFriendPage;
extern int gCenterFriendRow;
extern CenterWork *gCenterWork;
}


/* Page: typing a friend's name ("What's your friend's name?") on the full
 * keyboard, at most 9 cells. Opened from Change for a registered friend,
 * whose name it starts with, or from "Register with friend code" for a new
 * one. Once the friend code is known (wirelessly registered friends have it
 * from their record) it is drawn above, in groups of four digits under
 * "Friend Code". OK leads to AcceptFriendName. */
extern "C" void RunFriendNamePage(CenterScene *scene, int show, int first,
                                             int prepare) {
  if (prepare != 0)
    return;
  int worker = GetTransferHolder();
  if (show) {
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x14)), 0);
    scene->footerCallbacks[CENTER_BUTTON_BACK] = gCenterSteps[33] /* CancelFriendName */;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_OK] = gCenterSteps[141] /* AcceptFriendName */;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    MenuSprite *buttons = scene->footerButtons;
    buttons[CENTER_BUTTON_BACK].flags |= SCENE_CONTROL_LOCKED;
    buttons[CENTER_BUTTON_OK].flags |= SCENE_CONTROL_LOCKED;
    if (first) {
      int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
      u8 *work = (u8 *)gCenterWork;
      if (((CenterWifiWork *)(work + friendIndex))->friendUsed[0] != 0)
        MemCopyAsm(work + CENTER_FRIEND_NAMES_OFFSET + friendIndex * SAVE_NAME_BYTES, ((CenterWifiWork *)work)->typedName,
                   SAVE_NAME_BYTES, friendIndex);
      else
        MI_CpuFill8(((CenterWifiWork *)work)->typedName, 0, SAVE_NAME_BYTES);
    }
    int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
    int hasCode = 0;
    if (CENTER_WIFI->friendUsed[friendIndex] != 0 && Transfer_GetFriendCode(worker, friendIndex) != 0)
      hasCode = 1;
    SetBoardScreen(scene, hasCode ? CENTER_LAYOUT_NAME_AND_CODE : CENTER_LAYOUT_NAME);
    LayoutKeyboard(scene->keyboard, KEYBOARD_LAYOUT_FULL, 9, 0x76, 0x34);
    OpenCenterKeyboard(scene, CENTER_WIFI->typedName,
                    Pos(gCenterSteps[140] /* AcceptFriendName */.function, gCenterSteps[140].adjust - SCENE_CALLBACK_ADJUST),
                    Pos(gCenterSteps[139] /* CancelFriendName */.function, gCenterSteps[139].adjust - SCENE_CALLBACK_ADJUST),
                    *(s32 *)scene->footerButtons[CENTER_BUTTON_OK].motion <= 0,
                    *(s32 *)scene->footerButtons[CENTER_BUTTON_OK].motion > 0);
    SetOkFollowsKeyboard(scene, 1);
    scene->onPageShown = gCenterSteps[138] /* ShowFriendNameKeys */;
    if (hasCode) {
      // r2/r3 are leftovers: the comparator counts them as read through the
      // tail branch to 0x02021ea0.
      u64 code = Transfer_GetFriendCode(worker, friendIndex);
      SceneCharCanvas *canvas = &scene->text28BD8.charCanvas;
      const MenuCharCanvasMethods *methods = (const MenuCharCanvasMethods *)scene->text28BD8.charCanvas.methods;
      methods->clear(canvas, 0);
      u8 text[12];             /* a std::string */
      char digits[16];
      ClearThreeWords(text);
      StringReserve(text, 0xf);
      CallAndReturnNonZero(digits, (u32)code, (u32)(code >> 32)); /* code to 12 digits */
      int i;
      const char *separator = RunFriendNamePage_data_022084d8;
      for (i = 0; i < 12; i++) {
        if (i % 4 == 0 && i != 0) {
          Tag t1;
          int length = GetStringLength(text);
          StringReplaceRange(text, length, 0, separator,
                          separator + Strlen_020ab40c(separator),
                          t1);
        }
        char digit[1];
        Tag t2;
        digit[0] = digits[i];
        int length = GetStringLength(text);
        StringReplaceRange(text, length, 0, digit, digit + 1, t2);
      }
      DrawBoardText(scene, GetStringText(text), 0xa4, 0x15, 0x48, 1);
      StringDestruct(text);
      DrawBoardText(scene, (void *)GetMessageString(gMessageBank, CENTER_MESSAGE(0xa3)),
                      0x9b, 0x15, 0x60, 1);
      QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
    }
  } else {
    SetOkFollowsKeyboard(scene, 0);
    MenuSprite *buttons = scene->footerButtons;
    buttons[CENTER_BUTTON_BACK].flags &= ~SCENE_CONTROL_LOCKED;
    buttons[CENTER_BUTTON_OK].flags &= ~SCENE_CONTROL_LOCKED;
    if (!first) {
      SetControlVisibility(scene->keyboard, 0);
      SetBoardScreen(scene, CENTER_LAYOUT_FRIENDS);
      SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
    }
  }
  SetControlVisibility(&scene->cards[CENTER_CARD_CLIP], show == 0);
}
