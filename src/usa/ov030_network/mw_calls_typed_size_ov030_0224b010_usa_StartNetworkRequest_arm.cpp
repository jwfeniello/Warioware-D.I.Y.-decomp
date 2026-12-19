/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbSearchRecordsAsync ov030_0224b010_usa_StartNetworkRequest
#define gGdb target_022568b0
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define DWCi_GdbSakeRequestCallback target_0224b248
#define sakeGetStartRequestResult target_020765b8
#define DWCi_GdbPrintf target_0224b108
#define str_sakeSearchForRecords_failed_d target_02252490
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
