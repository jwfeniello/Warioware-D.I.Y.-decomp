/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmTransferRecordSlot ov005_021f9888_usa_ConfirmTransferRecordSlot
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
#define IncrementTransferCounter target_021f8634
#define SaveTransferChanges target_021f8284
#define MemClear target_020b68d0
#define ExpandTextMarkers target_0200c084
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptSingleA target_02038514
#define ResetTransferPromptFields target_021fff00
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Binding gNoCallback;
extern Action target_02204fa0[];
extern u8 gMessageBank[], *target_021a2b90, target_021a2b5f;
extern int target_021a2b84, target_021a2bc8;
u8 *GetTransferContext_020263b8();
int Transfer_FindFriendIndex(u8 *, u8 *), LookUpSaveRecordSlot(u8 *, u8 *, int *, int, int),
    Transfer_IsNetworkEntryFlag2Set(u8 *, int);
void Transfer_SetUniqueEntryAndFinalize(u8 *, u8 *, int), Transfer_ProcessStateUpdate(u8 *, int),
    MemCopyAsm(u8 *, u8 *, int), IncrementTransferCounter(u8 *),
    SaveTransferChanges(u8 *), MemClear(u8 *, int),
    SetMessageArg(u8 *, int, u8 *), ExpandTextMarkers(u8 *, u8 *),
    ShowTransferMenuPrompt(u8 *, u8 *, u8 *, u8 *),
    ShowPromptSingleA(u8 *, Binding, Binding), ResetTransferPromptFields(u8 *);
u8 *GetMessageString(u8 *, int);
}

extern "C" void ConfirmTransferRecordSlot(u8 *s) {
  int slot = 0;
  u8 *context = GetTransferContext_020263b8();
  int entry = target_021a2b84 + target_021a2bc8 * 5;
  int old = Transfer_FindFriendIndex(context, target_021a2b90 + 0x80),
      current = Transfer_FindFriendIndex(context, target_021a2b90 + 0x74);
  if (old == current)
    old = -1;
  if (old < 0 && current < 0) {
    if (!LookUpSaveRecordSlot(context, target_021a2b90 + 0x74, &slot, entry, 0)) {
      MemCopyAsm(*(u8 **)(s + 0x39fb0),
                      target_021a2b90 + 0x2e4 + entry * 19, 19);
      IncrementTransferCounter(s);
    }
  } else if (old >= 0 && current < 0) {
    slot = old;
    Transfer_SetUniqueEntryAndFinalize(context, target_021a2b90 + 0x74, old);
    target_021a2b5f = 1;
  } else if (old < 0 && current >= 0) {
    slot = current;
    if (!Transfer_IsNetworkEntryFlag2Set(context, current)) {
      Transfer_SetUniqueEntryAndFinalize(context, target_021a2b90 + 0x74, current);
      target_021a2b5f = 1;
    }
  } else if (old != current) {
    slot = current;
    Transfer_ProcessStateUpdate(context, old);
    target_021a2b5f = 1;
  }
  SaveTransferChanges(s);
  u8 digits[7];
  MemClear(digits, 7);
  int status = *(int *)(target_021a2b90 + 0x74c);
  int message;
  if (!status && !*(int *)(target_021a2b90 + 0x750))
    message = 0x70074;
  else if (!*(int *)(target_021a2b90 + 0x750))
    message = 0x70073;
  else if (!status)
    message = 0x70074;
  else
    message = 0x70073;
  if (message == 0x70073) {
    signed char *alphabet = (signed char *)GetMessageString(gMessageBank, 31);
    int used;
    int number = slot + 1;
    used = 0;
    if (number >= 10) {
      int j = 0;
      signed char *src = alphabet + (number / 10) * 3;
      do {
        signed char digit = src[j];
        ++j;
        digits[used] = digit;
        ++used;
      } while (j < 3);
    }
    int j = 0;
    signed char *src = alphabet + (number % 10) * 3;
    do {
      signed char digit = src[j];
      ++j;
      digits[used] = digit;
      ++used;
    } while (j < 3);
    digits[used] = 0;
  }
  SetMessageArg(s + 0x28cc8, 0, *(u8 **)(s + 0x39fb0));
  SetMessageArg(s + 0x28cc8, 1, digits);
  ExpandTextMarkers(s + 0x28cc8, GetMessageString(gMessageBank, message));
  ShowTransferMenuPrompt(s, *(u8 **)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
  ShowPromptSingleA(s, static_cast<Binding>(target_02204fa0[115]),
                  gNoCallback);
  ResetTransferPromptFields(s);
}
