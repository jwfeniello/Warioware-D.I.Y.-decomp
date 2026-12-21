#include "wwdiy/dwc_move.h"

/* Reads this player's records of a table; they are handed to `callback`. */
extern "C" int DWC_GdbGetMyRecordsAsync(const char *table, void *fieldNames, int fieldCount,
                                        GdbRecordsCallback callback, void *param)
{
    extern void *target_020766b4(void *sake, GdbRequest *, SakeCallback, void *); /* sakeGetMyRecords */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->getMy.table = table;
    request->getMy.fieldNames = fieldNames;
    request->getMy.fieldCount = fieldCount;
    request->getMy.callback = callback;
    if (!target_020766b4(gGdb.sake, request, DWCi_GdbSakeRequestCallback, param)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(615, str_sakeGetMyRecords_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_GET_MY_RECORDS, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_GET_MY_RECORDS);
    return GDB_ERROR_NONE;
}
