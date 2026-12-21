#include "wwdiy/dwc_move.h"

/* Deletes a record of this player. */
extern "C" int DWC_GdbDeleteRecordAsync(const char *table, int recordId)
{
    extern void *target_02076664(void *sake, GdbRequest *, SakeCallback, void *); /* sakeDeleteRecord */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->remove.table = table;
    request->remove.recordId = recordId;
    if (!target_02076664(gGdb.sake, request, DWCi_GdbSakeRequestCallback, 0)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(407, str_sakeDeleteRecord_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_DELETE_RECORD, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_DELETE_RECORD);
    return GDB_ERROR_NONE;
}
