/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_HandleFriendGPError ov030_0221a00c_usa_context
#define DWCi_StopFriendProcess target_02219534
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_StopFriendProcess();

/* Ends the friend service if GameSpy's result is an error (codes -71001
 * and on). */
u32 DWCi_HandleFriendGPError(u32 result, s32 unused, s32 code) {
    s32 detail;
    u32 gpResult;
    u32 error;

    error = result;
    detail = code;             /* never used: the results end at 4 */
    gpResult = error;
    if (gpResult == GP_NO_ERROR) {
        return 0U;
    }
    switch (gpResult) {
    default:
        break;
    case GP_MEMORY_ERROR:
        error = DWC_ERROR_FATAL;
        detail = -1;
        break;
    case GP_PARAMETER_ERROR:
        error = DWC_ERROR_FATAL;
        detail = -2;
        break;
    case GP_NETWORK_ERROR:
        error = DWC_ERROR_NETWORK;
        detail = -0xA;
        break;
    case GP_SERVER_ERROR:
        error = DWC_ERROR_NETWORK;
        detail = -0x14;
        break;
    }
    DWCi_StopFriendProcess((s32) error, detail + 0xFFFEEAA8);     /* -71000 */
    return gpResult;
}
