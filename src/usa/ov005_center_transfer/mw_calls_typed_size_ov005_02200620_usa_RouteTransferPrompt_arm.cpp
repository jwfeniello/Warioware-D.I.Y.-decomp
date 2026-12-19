/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPendingWifiError ov005_02200620_usa_RouteTransferPrompt
#define gNoCallback target_020bfc00
#define ShowWifiError target_02200164
#define Transfer_HasReportedError target_020264d8
#define Transfer_GetErrorState target_02026504
#define ShowRequestFailed target_02200344
#define SetCenterStep target_021fc004
#define GetTransferHolder target_020263b8
#define IsFatalWifiError target_02200328
#define Transfer_HasError target_020264ac
#define Transfer_HasStorageFailed target_020267f0
#define Transfer_HasDownloadFailed target_02026714
#define Transfer_Release target_02026418
#define Transfer_ClearStorageFailed target_02026800
#define Transfer_ClearDownloadFailed target_02026724
#define ClearWifiErrors target_022003f0
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern CenterWork *gCenterWork;
extern Callback gNoCallback;
int GetTransferHolder(), Transfer_HasReportedError(int worker), Transfer_GetErrorState(int worker),
    IsFatalWifiError(int), Transfer_HasError(int worker), Transfer_HasStorageFailed(int worker),
    Transfer_HasDownloadFailed(int worker);
void ShowWifiError(CenterScene *, Callback), Transfer_Release(int worker), /* ReleaseWorkerResources */
    Transfer_ClearStorageFailed(int worker), Transfer_ClearDownloadFailed(int worker), ShowRequestFailed(CenterScene *, Callback),
    SetCenterStep(CenterScene *, int, Callback), ClearWifiErrors(CenterScene *);
}

/* Shows the error of Nintendo WFC that is pending, if any, and returns whether
 * it did. After a disconnection the worker is shut down and OK runs
 * `onDisconnected`; a fatal error has no OK; when only a request failed, the
 * connection stays and OK runs `onFailed`. */
extern "C" int ShowPendingWifiError(CenterScene *scene, Callback onDisconnected, Callback onFailed) {
  int worker = GetTransferHolder();
  int reported = 0;
  int badFile = gCenterWork->failed;
  gCenterWork->failed = 0;
  if (Transfer_HasReportedError(worker)) {
    int state = Transfer_GetErrorState(worker);
    if (state == TRANSFER_ERROR_DISCONNECT ? 1 : state == TRANSFER_ERROR_LOCAL_DISCONNECT ? 1 : 0) {
      ShowWifiError(scene, onDisconnected);
      Transfer_Release(worker);
      return 1;
    }
    if (IsFatalWifiError(Transfer_GetErrorState(worker))) {
      ShowWifiError(scene, gNoCallback);
      return 1;
    }
    reported = 1;
  }
  if (!Transfer_HasReportedError(worker) && Transfer_HasError(worker))
    return 0;
  if (onFailed && (Transfer_HasStorageFailed(worker) || Transfer_HasDownloadFailed(worker))) {
    Transfer_ClearStorageFailed(worker);
    Transfer_ClearDownloadFailed(worker);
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
