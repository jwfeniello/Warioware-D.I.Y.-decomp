#include "wwdiy/dwc_move.h"

/* Changes fields of a record of this player. */
extern "C" int DWC_GdbUpdateRecordAsync(const char *table, int recordId, void *fields, int fieldCount)
{
    extern void *target_0207663c(void *sake, GdbRequest *, SakeCallback, void *); /* sakeUpdateRecord */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->update.table = table;
    request->update.recordId = recordId;
    request->update.fields = fields;
    request->update.fieldCount = fieldCount;
    if (!target_0207663c(gGdb.sake, request, DWCi_GdbSakeRequestCallback, 0)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(454, str_sakeUpdateRecord_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_UPDATE_RECORD, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_UPDATE_RECORD);
    return GDB_ERROR_NONE;
}
