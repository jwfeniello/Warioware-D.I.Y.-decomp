/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GdbSakeRequestCallback ov030_0224b248_usa_Function
#define DWCi_GdbPrintf target_0224b108
#define gGdbOperationNames target_0225229c
#define str_record_num_d target_02252570
#define gGdb target_022568b0
#define gGdbRequest target_022568c0
#define str_s_failed_d target_022524e8
#define DWCi_GdbHandleRequestResult target_0224bb54
#define str_table_field_num_record_id target_022524f8
#define str_table_record_id target_02252524
#define str_table_record_id_field_num target_02252544
#define str_table_limit_num_owned_num target_02252588
#define str_table_record_id_rating target_022525b4
#define str_record_num_1 target_022525e0
#define str_record_num_0 target_022525f4
#define str_count_d target_02252608
#define str_illegal_process_d target_02252618
/* NAMES END */
#include "wwdiy/dwc_move.h"

typedef void (*RandomRecordCallback)(int found, int *record, void *param);

/* Sake has answered a request: hands the answer to whoever asked, logs it,
 * and is ready for the next one. `output` depends on the operation: the
 * record's number, or how many records and where they are. */
extern "C" void DWCi_GdbSakeRequestCallback(void *sake, void *sakeRequest, int sakeResult, void *input,
                                            int *output, void *param)
{
    GdbWork *work = (GdbWork *)&gGdb;
    GdbRequest *request = &gGdbRequest;
    if (work->context.state != GDB_STATE_IN_ASYNC)
        return;
    int operation = work->context.operation;
    if (sakeResult != 0) {
        DWCi_GdbPrintf(1107, str_s_failed_d, gGdbOperationNames[operation], sakeResult);
        work->context.result = DWCi_GdbHandleRequestResult(work->context.operation, sakeResult);
        work->context.state = GDB_STATE_READY;
        work->context.operation = GDB_NONE;
        return;
    }
    work->context.result = GDB_RESULT_SUCCESS;
    switch (operation) {
    case GDB_CREATE_RECORD:
        *request->create.recordId = output[0];
        DWCi_GdbPrintf(1125, str_table_field_num_record_id, gGdbOperationNames[operation], request->create.table,
                       request->create.fieldCount, *request->create.recordId);
        break;
    case GDB_DELETE_RECORD:
        DWCi_GdbPrintf(1134, str_table_record_id, gGdbOperationNames[operation], request->remove.table,
                       request->remove.recordId);
        break;
    case GDB_UPDATE_RECORD:
        DWCi_GdbPrintf(1144, str_table_record_id_field_num, gGdbOperationNames[operation], request->update.table,
                       request->update.recordId, request->update.fieldCount);
        break;
    case GDB_GET_MY_RECORDS:
        DWCi_GdbPrintf(1153, str_record_num_d, gGdbOperationNames[operation], output[0]);
        work->request.getMy.callback(output[0], (void *)output[1], param);
        break;
    case GDB_GET_RECORD_LIMIT:
        *request->recordLimit.limit = output[0];
        *request->recordLimit.owned = output[1];
        DWCi_GdbPrintf(1166, str_table_limit_num_owned_num, gGdbOperationNames[operation],
                       request->recordLimit.table, *request->recordLimit.limit, *request->recordLimit.owned);
        break;
    case GDB_GET_RECORDS:
        DWCi_GdbPrintf(1175, str_record_num_d, gGdbOperationNames[operation], output[0]);
        work->request.getRecords.callback(output[0], (void *)output[1], param);
        break;
    case GDB_RATE_RECORD:
        DWCi_GdbPrintf(1186, str_table_record_id_rating, gGdbOperationNames[operation], request->rate.table,
                       request->rate.recordId, (int)request->rate.rating);
        break;
    case GDB_SEARCH_RECORDS:
        DWCi_GdbPrintf(1195, str_record_num_d, gGdbOperationNames[operation], output[0]);
        work->request.search.callback(output[0], (void *)output[1], param);
        break;
    case GDB_GET_RANDOM_RECORD:
        if (output[0] != 0) {
            DWCi_GdbPrintf(1204, str_record_num_1, gGdbOperationNames[operation]);
            request->random.callback(1, output, param);
        } else {
            DWCi_GdbPrintf(1207, str_record_num_0, gGdbOperationNames[operation]);
            request->random.callback(0, 0, param);
        }
        break;
    case GDB_GET_RECORD_COUNT:
        *request->recordCount.count = output[0];
        DWCi_GdbPrintf(1216, str_count_d, gGdbOperationNames[operation], *request->recordCount.count);
        break;
    default:
        DWCi_GdbPrintf(1222, str_illegal_process_d);
        break;
    }
    work->context.state = GDB_STATE_READY;
    work->context.operation = GDB_NONE;
}
