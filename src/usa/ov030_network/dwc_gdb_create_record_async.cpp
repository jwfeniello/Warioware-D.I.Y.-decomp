#include "wwdiy/dwc_move.h"

/* Adds a record to a table; its number will be written to *recordId. */
extern "C" int DWC_GdbCreateRecordAsync(const char *table, void *fields, int fieldCount, int *recordId)
{
    extern void *target_02076614(void *sake, GdbRequest *, SakeCallback, void *); /* sakeCreateRecord */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->create.table = table;
    request->create.fields = fields;
    request->create.fieldCount = fieldCount;
    request->create.recordId = recordId;
    if (!target_02076614(gGdb.sake, request, DWCi_GdbSakeRequestCallback, 0)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(365, str_sakeCreateRecord_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_CREATE_RECORD, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_CREATE_RECORD);
    return GDB_ERROR_NONE;
}
