/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPendingWifiError ov005_02200620_usa_RouteTransferPrompt
#define gNoCallback target_020bfc00
#define ShowWifiError target_02200164
#define IsTransferStateBReady target_020264d8
#define Transfer_GetWord31B0 target_02026504
#define ShowRequestFailed target_02200344
#define SetCenterStep target_021fc004
#define GetTransferContext_020263b8 target_020263b8
#define IsFatalWifiError target_02200328
#define IsTransferStateAReady target_020264ac
#define Transfer_GetByte31F7 target_020267f0
#define Transfer_GetByte31E7 target_02026714
#define Transfer_Call0202178c target_02026418
#define SetTransferFlag317E target_02026800
#define SetTransferFlag314B target_02026724
#define ClearWifiErrors target_022003f0
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern CenterWork *gCenterWork;
extern Callback gNoCallback;
int GetTransferContext_020263b8(), IsTransferStateBReady(int worker), Transfer_GetWord31B0(int worker),
    IsFatalWifiError(int), IsTransferStateAReady(int worker), Transfer_GetByte31F7(int worker),
    Transfer_GetByte31E7(int worker);
void ShowWifiError(CenterScene *, Callback), Transfer_Call0202178c(int worker), /* ReleaseWorkerResources */
    SetTransferFlag317E(int worker), SetTransferFlag314B(int worker), ShowRequestFailed(CenterScene *, Callback),
    SetCenterStep(CenterScene *, int, Callback), ClearWifiErrors(CenterScene *);
}

/* Shows the error of Nintendo WFC that is pending, if any, and returns whether
 * it did. After a disconnection the worker is shut down and OK runs
 * `onDisconnected`; a fatal error has no OK; when only a request failed, the
 * connection stays and OK runs `onFailed`. */
extern "C" int ShowPendingWifiError(CenterScene *scene, Callback onDisconnected, Callback onFailed) {
  int worker = GetTransferContext_020263b8();
  int reported = 0;
  int badFile = gCenterWork->failed;
  gCenterWork->failed = 0;
  if (IsTransferStateBReady(worker)) {
    int state = Transfer_GetWord31B0(worker);
    if (state == TRANSFER_ERROR_DISCONNECT ? 1 : state == TRANSFER_ERROR_LOCAL_DISCONNECT ? 1 : 0) {
      ShowWifiError(scene, onDisconnected);
      Transfer_Call0202178c(worker);
      return 1;
    }
    if (IsFatalWifiError(Transfer_GetWord31B0(worker))) {
      ShowWifiError(scene, gNoCallback);
      return 1;
    }
    reported = 1;
  }
  if (!IsTransferStateBReady(worker) && IsTransferStateAReady(worker))
    return 0;
  if (onFailed && (Transfer_GetByte31F7(worker) || Transfer_GetByte31E7(worker))) {
    SetTransferFlag317E(worker);
    SetTransferFlag314B(worker);
    if (reported)
      ShowWifiError(scene, onFailed);
    else
      ShowRequestFailed(scene, onFailed);
    SetCenterStep(scene, 0, gNoCallback);
    return 1;
  }
  if (badFile) {
    ShowRequestFailed(scene, onFailed);
    SetCenterStep(scene, 0, gNoCallback);
    return 1;
  }
  if (reported)
    ClearWifiErrors(scene);
  return 0;
}
