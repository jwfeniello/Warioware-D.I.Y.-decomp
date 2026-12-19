/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbUpdateRecordAsync ov030_0224ab8c_usa_StartNetworkRequest
#define gGdb target_022568b0
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define DWCi_GdbSakeRequestCallback target_0224b248
#define sakeGetStartRequestResult target_020765b8
#define DWCi_GdbPrintf target_0224b108
#define str_sakeUpdateRecord_failed_d target_02252364
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
