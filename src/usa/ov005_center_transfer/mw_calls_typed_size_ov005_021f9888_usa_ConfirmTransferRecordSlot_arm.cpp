/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterPartner ov005_021f9888_usa_ConfirmTransferRecordSlot
#define gMessageBank target_021a2760
#define Transfer_FindFriendIndex target_02026664
#define Transfer_SetUniqueEntryAndFinalize target_020266c4
#define SetMessageArg target_0200c250
#define GetMessageString target_0200c3cc
#define gNoCallback target_020bfc00
#define GetTransferContext_020263b8 target_020263b8
#define LookUpSaveRecordSlot target_0202669c
#define Transfer_IsNetworkEntryFlag2Set target_02026634
#define Transfer_ProcessStateUpdate target_020266d4
#define MemCopyAsm target_020956d8
#define CountRegisteredFriend target_021f8634
#define SaveFriendRoster target_021f8284
#define MemClear target_020b68d0
#define ExpandTextMarkers target_0200c084
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* Member pointers of the scene converted to its control, the receiver. */
struct Receiver {
  unsigned char base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Binding gNoCallback;
extern Action gCenterSteps[];
extern unsigned char gMessageBank[], gCenterFriendsChanged;
extern CenterWork *gCenterWork;
extern int gCenterFriendRow, gCenterFriendPage;
unsigned char *GetTransferContext_020263b8();
int Transfer_FindFriendIndex(unsigned char *worker, TransferFriend *),
    LookUpSaveRecordSlot(unsigned char *worker, TransferFriend *, int *outIndex, int friendIndex, int probe),
    Transfer_IsNetworkEntryFlag2Set(unsigned char *worker, int friendIndex);
void Transfer_SetUniqueEntryAndFinalize(unsigned char *worker, TransferFriend *, int friendIndex),
    Transfer_ProcessStateUpdate(unsigned char *worker, int friendIndex), /* deletes the friend */
    MemCopyAsm(unsigned char *, unsigned char *, int), CountRegisteredFriend(CenterScene *),
    SaveFriendRoster(CenterScene *), MemClear(unsigned char *, int),
    SetMessageArg(MenuTextBuffer *, int, unsigned char *), ExpandTextMarkers(MenuTextBuffer *, unsigned char *),
    ShowWindowText(CenterScene *, unsigned char *, MenuWidget *, BgLayer *),
    ShowPromptSingleA(CenterScene *, Binding, Binding), StopWatchingLink(CenterScene *);
unsigned char *GetMessageString(unsigned char *, int);
}

/* Registering wirelessly succeeded: puts the partner in the roster and saves
 * it. The partner is looked up by friend record (`old`) and by exchange token
 * (`current`): a new one goes into the selected entry with the name received;
 * a known one keeps its entry, with the newer record; an entry left twice is
 * deleted. Says "Registered to friend roster!" or, if known to either system,
 * "{0} was already registered as #{1} in your friend roster.", and then
 * closes the link. */
extern "C" void RegisterPartner(CenterScene *scene) {
  int index = 0;
  unsigned char *worker = GetTransferContext_020263b8();
  int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
  int old = Transfer_FindFriendIndex(worker, &CENTER_WIFI->partnerFriend),
      current = Transfer_FindFriendIndex(worker, &CENTER_WIFI->partnerToken);
  if (old == current)
    old = -1;
  if (old < 0 && current < 0) {
    if (!LookUpSaveRecordSlot(worker, &CENTER_WIFI->partnerToken, &index, friendIndex, 0)) {
      MemCopyAsm((unsigned char *)scene->partnerName,
                      (unsigned char *)gCenterWork + CENTER_FRIEND_NAMES_OFFSET + friendIndex * SAVE_NAME_BYTES,
                      SAVE_NAME_BYTES);
      CountRegisteredFriend(scene);
    }
  } else if (old >= 0 && current < 0) {
    index = old;
    Transfer_SetUniqueEntryAndFinalize(worker, &CENTER_WIFI->partnerToken, old);
    gCenterFriendsChanged = 1;
  } else if (old < 0 && current >= 0) {
    index = current;
    if (!Transfer_IsNetworkEntryFlag2Set(worker, current)) {
      Transfer_SetUniqueEntryAndFinalize(worker, &CENTER_WIFI->partnerToken, current);
      gCenterFriendsChanged = 1;
    }
  } else if (old != current) {
    index = current;
    Transfer_ProcessStateUpdate(worker, old);
    gCenterFriendsChanged = 1;
  }
  SaveFriendRoster(scene);
  unsigned char digits[2 * KEYBOARD_CELL_BYTES + 1];
  MemClear(digits, 7);
  int status = CENTER_WIFI->friendResult;
  int message;
  if (!status && !CENTER_WIFI->partnerFriendResult)
    message = CENTER_MESSAGE(0x74);
  else if (!CENTER_WIFI->partnerFriendResult)
    message = CENTER_MESSAGE(0x73);
  else if (!status)
    message = CENTER_MESSAGE(0x74);
  else
    message = CENTER_MESSAGE(0x73);
  if (message == CENTER_MESSAGE(0x73)) {
    /* The entry's number (1-50) in the number keyboard's digits, three UTF-8
     * bytes each. */
    signed char *numerals = (signed char *)GetMessageString(gMessageBank, 31);
    int used;
    int number = index + 1;
    used = 0;
    if (number >= 10) {
      int j = 0;
      signed char *src = numerals + (number / 10) * KEYBOARD_CELL_BYTES;
      do {
        signed char digit = src[j];
        ++j;
        digits[used] = digit;
        ++used;
      } while (j < KEYBOARD_CELL_BYTES);
    }
    int j = 0;
    signed char *src = numerals + (number % 10) * KEYBOARD_CELL_BYTES;
    do {
      signed char digit = src[j];
      ++j;
      digits[used] = digit;
      ++used;
    } while (j < KEYBOARD_CELL_BYTES);
    digits[used] = 0;
  }
  SetMessageArg(&scene->textBuffer, 0, (unsigned char *)scene->partnerName);
  SetMessageArg(&scene->textBuffer, 1, digits);
  ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, message));
  ShowWindowText(scene, (unsigned char *)scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
  ShowPromptSingleA(scene, static_cast<Binding>(gCenterSteps[115] /* EndFriendExchange */),
                  gNoCallback);
  StopWatchingLink(scene);
}
