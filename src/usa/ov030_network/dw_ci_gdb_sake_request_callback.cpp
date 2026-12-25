#include "wwdiy/dwc_move.h"

typedef void (*RandomRecordCallback)(int found, int *record, void *param);

/* Sake has answered a request: hands the answer to whoever asked, logs it,
 * and is ready for the next one. `output` depends on the operation: the
 * record's number, or how many records and where they are. */
extern "C" void DWCi_GdbSakeRequestCallback(void *sake, void *sakeRequest, int sakeResult, void *input,
                                            int *output, void *param)
{
    int operation = gGdb.operation;
    if (gGdb.state != GDB_STATE_IN_ASYNC)
        return;
    if (sakeResult != 0) {
        DWCi_GdbPrintf(1107, str_s_failed_d, gGdbOperationNames[operation], sakeResult);
        gGdb.result = DWCi_GdbHandleRequestResult(gGdb.operation, sakeResult);
        gGdb.state = GDB_STATE_READY;
        gGdb.operation = GDB_NONE;
        return;
    }
    gGdb.result = GDB_RESULT_SUCCESS;
    switch (operation) {
    case GDB_CREATE_RECORD: {
        GdbRequest *const request = &gGdbRequest;
        *request->create.recordId = output[0];
        DWCi_GdbPrintf(1125, str_table_field_num_record_id, gGdbOperationNames[operation], request->create.table,
                       request->create.fieldCount, *request->create.recordId);
        break;
    }
    case GDB_DELETE_RECORD: {
        GdbRequest *const request = &gGdbRequest;
        DWCi_GdbPrintf(1134, str_table_record_id, gGdbOperationNames[operation], request->remove.table,
                       request->remove.recordId);
        break;
    }
    case GDB_UPDATE_RECORD: {
        GdbRequest *const request = &gGdbRequest;
        DWCi_GdbPrintf(1144, str_table_record_id_field_num, gGdbOperationNames[operation], request->update.table,
                       request->update.recordId, request->update.fieldCount);
        break;
    }
    case GDB_GET_MY_RECORDS:
        DWCi_GdbPrintf(1153, str_record_num_d, gGdbOperationNames[operation], output[0]);
        ((GdbWork *)&gGdb)->request.getMy.callback(output[0], (void *)output[1], param);
        break;
    case GDB_GET_RECORD_LIMIT:
        *gGdbRequest.recordLimit.limit = output[0];
        *gGdbRequest.recordLimit.owned = output[1];
        DWCi_GdbPrintf(1166, str_table_limit_num_owned_num, gGdbOperationNames[operation],
                       gGdbRequest.recordLimit.table, *gGdbRequest.recordLimit.limit, *gGdbRequest.recordLimit.owned);
        break;
    case GDB_GET_RECORDS:
        DWCi_GdbPrintf(1175, str_record_num_d, gGdbOperationNames[operation], output[0]);
        ((GdbWork *)&gGdb)->request.getRecords.callback(output[0], (void *)output[1], param);
        break;
    case GDB_RATE_RECORD: {
        GdbRequest *const request = &gGdbRequest;
        DWCi_GdbPrintf(1186, str_table_record_id_rating, gGdbOperationNames[operation], request->rate.table,
                       request->rate.recordId, (int)request->rate.rating);
        break;
    }
    case GDB_SEARCH_RECORDS:
        DWCi_GdbPrintf(1195, str_record_num_d, gGdbOperationNames[operation], output[0]);
        ((GdbWork *)&gGdb)->request.search.callback(output[0], (void *)output[1], param);
        break;
    case GDB_GET_RANDOM_RECORD: {
        GdbRequest *const request = &gGdbRequest;
        if (output[0] != 0) {
            DWCi_GdbPrintf(1204, str_record_num_1, gGdbOperationNames[operation]);
            request->random.callback(1, output, param);
        } else {
            DWCi_GdbPrintf(1207, str_record_num_0, gGdbOperationNames[operation]);
            request->random.callback(0, 0, param);
        }
        break;
    }
    case GDB_GET_RECORD_COUNT: {
        GdbRequest *const request = &gGdbRequest;
        *request->recordCount.count = output[0];
        DWCi_GdbPrintf(1216, str_count_d, gGdbOperationNames[operation], *request->recordCount.count);
        break;
    }
    default:
        DWCi_GdbPrintf(1222, str_illegal_process_d);
        break;
    }
    gGdb.state = GDB_STATE_READY;
    gGdb.operation = GDB_NONE;
}
