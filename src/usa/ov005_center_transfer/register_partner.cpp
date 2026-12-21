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
unsigned char *GetTransferHolder();
int Transfer_FindFriendIndex(unsigned char *worker, TransferFriend *),
    Transfer_AddFriendRecord(unsigned char *worker, TransferFriend *, int *outIndex, int friendIndex, int probe),
    Transfer_IsFriendMutual(unsigned char *worker, int friendIndex);
void Transfer_SetFriendAt(unsigned char *worker, TransferFriend *, int friendIndex),
    Transfer_DeleteFriend(unsigned char *worker, int friendIndex), /* deletes the friend */
    MI_CpuCopy8(unsigned char *, unsigned char *, int), CountRegisteredFriend(CenterScene *),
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
  unsigned char *worker = GetTransferHolder();
  int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
  int old = Transfer_FindFriendIndex(worker, &CENTER_WIFI->partnerFriend),
      current = Transfer_FindFriendIndex(worker, &CENTER_WIFI->partnerToken);
  if (old == current)
    old = -1;
  if (old < 0 && current < 0) {
    if (!Transfer_AddFriendRecord(worker, &CENTER_WIFI->partnerToken, &index, friendIndex, 0)) {
      MI_CpuCopy8((unsigned char *)scene->partnerName,
                      (unsigned char *)gCenterWork + CENTER_FRIEND_NAMES_OFFSET + friendIndex * SAVE_NAME_BYTES,
                      SAVE_NAME_BYTES);
      CountRegisteredFriend(scene);
    }
  } else if (old >= 0 && current < 0) {
    index = old;
    Transfer_SetFriendAt(worker, &CENTER_WIFI->partnerToken, old);
    gCenterFriendsChanged = 1;
  } else if (old < 0 && current >= 0) {
    index = current;
    if (!Transfer_IsFriendMutual(worker, current)) {
      Transfer_SetFriendAt(worker, &CENTER_WIFI->partnerToken, current);
      gCenterFriendsChanged = 1;
    }
  } else if (old != current) {
    index = current;
    Transfer_DeleteFriend(worker, old);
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
