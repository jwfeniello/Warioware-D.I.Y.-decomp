#include "wwdiy/dwc_move.h"

/* Searches a table; `options` is the rest of Sake's input (filter, order,
 * first record, how many, and so on). The records go to `callback`. */
extern "C" int DWC_GdbSearchRecordsAsync(const char *table, void *fieldNames, int fieldCount,
                                         const int *options, GdbRecordsCallback callback, void *param)
{
    extern void *target_0207668c(void *sake, GdbRequest *, SakeCallback, void *); /* sakeSearchForRecords */
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->search.table = table;
    request->search.fieldNames = fieldNames;
    request->search.fieldCount = fieldCount;
    request->search.options[0] = options[0];
    request->search.options[1] = options[1];
    request->search.options[2] = options[2];
    request->search.options[3] = options[3];
    request->search.options[4] = options[4];
    request->search.options[5] = options[5];
    request->search.options[6] = options[6];
    request->search.options[7] = options[7];
    request->search.options[8] = options[8];
    request->search.callback = callback;
    if (!target_0207668c(gGdb.sake, request, DWCi_GdbSakeRequestCallback, param)) {
        int sakeResult = sakeGetStartRequestResult(gGdb.sake);
        DWCi_GdbPrintf(801, str_sakeSearchForRecords_failed_d, sakeResult);
        return DWCi_GdbHandleStartRequestResult(GDB_SEARCH_RECORDS, sakeResult);
    }
    DWCi_GdbSetAsyncStatus(GDB_SEARCH_RECORDS);
    return GDB_ERROR_NONE;
}
