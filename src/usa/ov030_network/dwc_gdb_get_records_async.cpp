#include "wwdiy/dwc_move.h"

/* Reads records by their numbers; they are handed to `callback`. */
extern "C" int DWC_GdbGetRecordsAsync(const char *table, void *recordIds, int recordCount, void *fieldNames,
                                      int fieldCount, GdbRecordsCallback callback, void *param)
{
    extern void *target_020766dc(void *sake, GdbRequest *, SakeCallback, void *); /* sakeGetSpecificRecords */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->getRecords.table = table;
    request->getRecords.recordIds = recordIds;
    request->getRecords.recordCount = recordCount;
    request->getRecords.fieldNames = fieldNames;
    request->getRecords.fieldCount = fieldCount;
    request->getRecords.callback = callback;
    if (!target_020766dc(gGdb.sake, request, DWCi_GdbSakeRequestCallback, param)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(703, str_sakeGetSpecificRecords_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_GET_RECORDS, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_GET_RECORDS);
    return GDB_ERROR_NONE;
}
