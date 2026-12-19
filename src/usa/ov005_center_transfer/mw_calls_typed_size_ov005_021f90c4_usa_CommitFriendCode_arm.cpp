/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcceptFriendCode ov005_021f90c4_usa_CommitFriendCode
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gNoCallback target_020bfc00
#define GetTransferHolder target_020263b8
#define Transfer_GetFriendCode target_02026614
#define Transfer_SetFriendByCode target_020266b4
#define Transfer_AddFriendCode target_02026674
#define strcmp target_020ab570
#define GetKeyboardResult target_0203b55c
#define MI_CpuCopy8 target_020956d8
#define CountRegisteredFriend target_021f8634
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define UseKeyboardButtons target_021f8c80
#define HighlightControl target_02201a5c
#define SetOkFollowsKeyboard target_021f8598
#define SlideToPage target_021fbd50
#define AcceptFriendCode_data_02205048 target_02205048
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep21RunFriendListPage AcceptFriendCode_data_02205048
typedef unsigned long long U64;
/* A text cell is three UTF-8 bytes; the digits differ in the last one. */
#define DIGIT_BYTE(text, cell) (text)[KEYBOARD_CELL_BYTES * (cell) + 2]
extern "C" {
extern CenterWork *gCenterWork;
extern int gCenterFriendPage, gCenterFriendRow;
extern SceneCallback gCenterSteps[], gStep21RunFriendListPage, gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
unsigned char *GetTransferHolder();
U64 Transfer_GetFriendCode(unsigned char *worker, int friendIndex);
int Transfer_SetFriendByCode(unsigned char *worker, U64 code, int friendIndex),
    Transfer_AddFriendCode(unsigned char *worker, U64 code, int, int friendIndex, int);
int strcmp(unsigned char *, unsigned char *);
void GetKeyboardResult(Keyboard *, signed char *, int),
    MI_CpuCopy8(unsigned char *, unsigned char *, int), CountRegisteredFriend(CenterScene *),
    ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    UseKeyboardButtons(CenterScene *, int),
    HighlightControl(CenterScene *, void *, int, int), SetOkFollowsKeyboard(CenterScene *, int),
    SlideToPage(CenterScene *, int, SceneCallback page, int first);
}

/* OK on the friend code: reads the 12 digits typed into a number and asks the
 * Wi-Fi worker to register it for the selected entry (with the name typed
 * before), or to change a registered friend's code. A refused code shows "The
 * friend code is incorrect.", "This friend code has already been registered."
 * or "This is your own friend code."; else back to the roster. */
extern "C" void AcceptFriendCode(CenterScene *scene) {
  int unchanged = 0;
  int i;
  CenterWifiWork *work;
  int error;
  int friendIndex;
  unsigned char *worker = GetTransferHolder();
  signed char *digits = (signed char *)GetMessageString(gMessageBank, 31); /* the number keys, 0 first */
  CENTER_WIFI->typedCode = 0;
  signed char text[12 * KEYBOARD_CELL_BYTES + 1];
  GetKeyboardResult(scene->keyboard, text, 1);
  work = CENTER_WIFI;
  U64 place = 100000000000ULL;
  for (i = 0; i < 12; ++i) {
    if (!text[KEYBOARD_CELL_BYTES * i])
      break;
    for (int j = 0; j < 10; ++j) {
      if (DIGIT_BYTE(text, i) == DIGIT_BYTE(digits, j)) {
        work->typedCode += place * j;
        break;
      }
    }
    place /= 10;
  }
  friendIndex = gCenterFriendRow + CENTER_FRIEND_PAGE * gCenterFriendPage;
  int status;
  error = -1;
  if (((CenterWifiWork *)((unsigned char *)work + friendIndex))->friendUsed[0]) {
    U64 code = work->typedCode;
    if (code == Transfer_GetFriendCode(worker, friendIndex)) {
      status = TRANSFER_FRIEND_DONE;
      work = CENTER_WIFI;
      if (!strcmp(work->typedName, (unsigned char *)work + CENTER_FRIEND_NAMES_OFFSET + friendIndex * SAVE_NAME_BYTES))
        unchanged = 1;
    } else
      status = Transfer_SetFriendByCode(worker, code, friendIndex);
  } else
    status = Transfer_AddFriendCode(worker, work->typedCode, 0, friendIndex, 0);
  switch (status) {
  case TRANSFER_FRIEND_DONE:
    if (!unchanged) {
      work = CENTER_WIFI;
      MI_CpuCopy8(work->typedName, (unsigned char *)work + CENTER_FRIEND_NAMES_OFFSET + friendIndex * SAVE_NAME_BYTES,
                 SAVE_NAME_BYTES);
      CountRegisteredFriend(scene);
    }
    break;
  case TRANSFER_FRIEND_LOCKED:
  case TRANSFER_FRIEND_FULL:
    error = CENTER_MESSAGE(0x76);
    break;
  case TRANSFER_FRIEND_INVALID:
    error = CENTER_MESSAGE(0x76);
    break;
  case TRANSFER_FRIEND_KNOWN:
    error = CENTER_MESSAGE(0x70);
    break;
  case TRANSFER_FRIEND_SELF:
    error = CENTER_MESSAGE(0x79);
    break;
  }
  if (error >= 0) {
    ShowWindowText(scene, GetMessageString(gMessageBank, error), &scene->control28610,
                    &scene->baseWindow1);
    SceneCallback onOk = gCenterSteps[127] /* ReopenCodeKeyboard */;
    onOk.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onOk, gNoCallback);
  } else {
    UseKeyboardButtons(scene, 0);
    HighlightControl(scene, CENTER_FOOTER_BUTTON(scene, CENTER_BUTTON_OK), 1, 0);
    SetOkFollowsKeyboard(scene, 0);
    SlideToPage(scene, 0, gStep21RunFriendListPage, 0);
  }
}
