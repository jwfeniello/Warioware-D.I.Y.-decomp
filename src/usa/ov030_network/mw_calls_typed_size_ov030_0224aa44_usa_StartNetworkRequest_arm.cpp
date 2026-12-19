/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbCreateRecordAsync ov030_0224aa44_usa_StartNetworkRequest
#define gGdb target_022568b0
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define DWCi_GdbSakeRequestCallback target_0224b248
#define sakeGetStartRequestResult target_020765b8
#define DWCi_GdbPrintf target_0224b108
#define str_sakeCreateRecord_failed_d target_02252324
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
