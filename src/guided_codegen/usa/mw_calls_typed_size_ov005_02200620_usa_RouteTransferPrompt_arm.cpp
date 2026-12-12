/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RouteTransferPrompt ov005_02200620_usa_RouteTransferPrompt
#define gNoCallback target_020bfc00
#define ShowMenuStatusDetails target_02200164
#define IsTransferStateBReady target_020264d8
#define Transfer_GetWord31B0 target_02026504
#define OpenMenuActionDialog target_02200344
#define SetTransferPromptCallback target_021fc004
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferStatus3Or5 target_02200328
#define IsTransferStateAReady target_020264ac
#define Transfer_GetByte31F7 target_020267f0
#define Transfer_GetByte31E7 target_02026714
#define Transfer_Call0202178c target_02026418
#define SetTransferFlag317E target_02026800
#define SetTransferFlag314B target_02026724
#define ClearTransferContextFlags target_022003f0
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern u8 *target_021a2b90;
extern Callback gNoCallback;
int GetTransferContext_020263b8(), IsTransferStateBReady(int), Transfer_GetWord31B0(int),
    IsTransferStatus3Or5(int), IsTransferStateAReady(int), Transfer_GetByte31F7(int),
    Transfer_GetByte31E7(int);
void ShowMenuStatusDetails(u8 *, Callback), Transfer_Call0202178c(int),
    SetTransferFlag317E(int), SetTransferFlag314B(int), OpenMenuActionDialog(u8 *, Callback),
    SetTransferPromptCallback(u8 *, int, Callback), ClearTransferContextFlags(u8 *);
}

extern "C" int RouteTransferPrompt(u8 *s, Callback first,
                                                      Callback second) {
  int slot = GetTransferContext_020263b8();
  int pending = 0;
  int previous = *target_021a2b90;
  *target_021a2b90 = 0;
  if (IsTransferStateBReady(slot)) {
    int mode = Transfer_GetWord31B0(slot);
    if (mode == 2 ? 1 : mode == 4 ? 1 : 0) {
      ShowMenuStatusDetails(s, first);
      Transfer_Call0202178c(slot);
      return 1;
    }
    if (IsTransferStatus3Or5(Transfer_GetWord31B0(slot))) {
      ShowMenuStatusDetails(s, gNoCallback);
      return 1;
    }
    pending = 1;
  }
  if (!IsTransferStateBReady(slot) && IsTransferStateAReady(slot))
    return 0;
  if (second && (Transfer_GetByte31F7(slot) || Transfer_GetByte31E7(slot))) {
    SetTransferFlag317E(slot);
    SetTransferFlag314B(slot);
    if (pending)
      ShowMenuStatusDetails(s, second);
    else
      OpenMenuActionDialog(s, second);
    SetTransferPromptCallback(s, 0, gNoCallback);
    return 1;
  }
  if (previous) {
    OpenMenuActionDialog(s, second);
    SetTransferPromptCallback(s, 0, gNoCallback);
    return 1;
  }
  if (pending)
    ClearTransferContextFlags(s);
  return 0;
}
