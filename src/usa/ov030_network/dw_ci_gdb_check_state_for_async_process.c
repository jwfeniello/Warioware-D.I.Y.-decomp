#include "wwdiy/dwc_move.h"

/* Whether no request can be made now: without a start, while one is running,
 * or after a DWC error. Then *error tells which. */
int DWCi_GdbCheckStateForAsyncProcess(int *error)
{
    if (DWCi_IsError() != 0) {
        DWCi_GdbPrintf(1058, str_in_dwc_error_d, DWC_GetLastError(0));
        if (error != NULL) {
            *error = GDB_ERROR_IN_DWC_ERROR;
        }
        return 1;
    }
    switch (gGdb.state) {
    case GDB_STATE_NOT_INITIALIZED:
        DWCi_GdbPrintf(1065, str_not_initialized);
        if (error != NULL) {
            *error = GDB_ERROR_NOT_INITIALIZED;
        }
        return 1;
    case GDB_STATE_IN_ASYNC:
        DWCi_GdbPrintf(1070, str_in_async_process);
        if (error != NULL) {
            *error = GDB_ERROR_IN_ASYNC;
        }
        return 1;
    default:
        return 0;
    }
}
