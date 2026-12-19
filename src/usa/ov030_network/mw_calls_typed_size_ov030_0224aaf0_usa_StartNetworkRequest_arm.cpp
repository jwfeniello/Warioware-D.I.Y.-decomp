/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbDeleteRecordAsync ov030_0224aaf0_usa_StartNetworkRequest
#define gGdb target_022568b0
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define DWCi_GdbSakeRequestCallback target_0224b248
#define sakeGetStartRequestResult target_020765b8
#define DWCi_GdbPrintf target_0224b108
#define str_sakeDeleteRecord_failed_d target_02252344
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
