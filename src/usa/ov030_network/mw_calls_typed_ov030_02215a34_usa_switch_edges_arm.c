/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GetLastErrorEx ov030_02215a34_usa_switch_edges
#define gDwcError target_02252840
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern DwcError gDwcError;

/* The last error, its code, and what the game must do about it: 1 nothing,
 * 2 show it, 3 shut down the friends match, 4 the HTTP part, 5 the download
 * part, 6 disconnect, 7 end Wi-Fi play (after the names in DWCErrorType). */
s32 DWC_GetLastErrorEx(u32 *code, u32 *type) {
    if (code != NULL) {
        *code = gDwcError.code;
    }
    if (type != NULL) {
        switch (gDwcError.error) {
        case DWC_ERROR_AUTH_ANY:
        case DWC_ERROR_AUTH_OUT_OF_SERVICE:
        case DWC_ERROR_AUTH_STOP_SERVICE:
        case DWC_ERROR_AC_ANY:
        case DWC_ERROR_DISCONNECTED:
            *type = 6;
            break;
        case DWC_ERROR_NETWORK:
            *type = 3;
            break;
        case DWC_ERROR_GHTTP_ANY:
            *type = 4;
            break;
        case DWC_ERROR_FRIENDS_SHORTAGE:
        case DWC_ERROR_NOT_FRIEND_SERVER:
        case DWC_ERROR_MO_SC_CONNECT_BLOCK:
        case DWC_ERROR_SERVER_FULL:
            *type = 1;
            break;
        case DWC_ERROR_DS_MEMORY_ANY:
        case DWC_ERROR_FATAL:
            *type = 7;
            break;
        case DWC_ERROR_ND_ANY:
            *type = 5;
            break;
        case DWC_ERROR_ND_HTTP:
        case DWC_ERROR_SVL_HTTP:
        case DWC_ERROR_PROF_HTTP:
            *type = 6;
            break;
        case DWC_ERROR_SVL_ANY:
        case DWC_ERROR_PROF_ANY:
        case 20:
        case 21:
            *type = 2;
            break;
        default:
        case DWC_ERROR_NONE:
            *type = 0;
            break;
        }
    }
    return (s32) gDwcError.error;
}
