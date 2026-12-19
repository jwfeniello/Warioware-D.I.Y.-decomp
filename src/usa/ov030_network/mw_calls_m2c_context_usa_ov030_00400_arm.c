/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_HandleSBError ov030_02220ff4_usa_context
#define dwc_match_DWCi_HandleGPError ov030_02220f80_usa_context
#define DWCi_StopMatching target_0221bebc
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_StopMatching();

/* Ends the matchmaking if GameSpy's server browser reports an error (codes
 * -85001 and on). */
u32 DWCi_HandleSBError(u32 result, s32 unused, s32 code) {
    s32 detail;
    u32 sbResult;
    u32 error;

    error = result;
    detail = code;             /* never used: the results end at 6 */
    sbResult = error;
    if (sbResult == 0) {
        return 0U;
    }
    switch (sbResult) {
    default:
        break;
    case 1:                    /* socket */
        error = DWC_ERROR_NETWORK;
        detail = -0x32;
        break;
    case 2:                    /* name server */
        error = DWC_ERROR_NETWORK;
        detail = -0x1E;
        break;
    case 3:                    /* connection */
        error = DWC_ERROR_NETWORK;
        detail = -0x14;
        break;
    case 4:                    /* data */
        error = DWC_ERROR_NETWORK;
        detail = -0x28;
        break;
    case 5:                    /* memory */
        error = DWC_ERROR_FATAL;
        detail = -1;
        break;
    case 6:                    /* parameter */
        error = DWC_ERROR_FATAL;
        detail = -2;
        break;
    }
    DWCi_StopMatching((s32) error, detail + 0xFFFEB3F8);       /* -85000 */
    return sbResult;
}

/* The same for the results of the gp functions (codes -81001 and on). */
u32 dwc_match_DWCi_HandleGPError(u32 result, s32 unused, s32 code) {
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
    DWCi_StopMatching((s32) error, detail + 0xFFFEC398);       /* -81000 */
    return gpResult;
}
