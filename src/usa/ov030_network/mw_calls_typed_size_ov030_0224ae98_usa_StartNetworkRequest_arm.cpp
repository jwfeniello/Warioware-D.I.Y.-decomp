/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbGetMyRecordsAsync ov030_0224ae98_usa_StartNetworkRequest
#define gGdb target_022568b0
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define DWCi_GdbSakeRequestCallback target_0224b248
#define sakeGetStartRequestResult target_020765b8
#define DWCi_GdbPrintf target_0224b108
#define str_sakeGetMyRecords_failed_d target_0225244c
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
