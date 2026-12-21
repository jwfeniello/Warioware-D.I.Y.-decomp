#include "wwdiy/dwc_move.h"

/* The download is over: hands the file to whoever asked. */
void DWCi_GdbDownloadCallback(const char *buffer, int size, int error, void *param)
{
    if (error != 0) {
        DWCi_GdbPrintf(1277, str_file_download_failed_d, error);
        gGdb.state = GDB_STATE_READY;
        gGdb.operation = GDB_NONE;
        gGdb.result = GDB_RESULT_GHTTP;
        return;
    }
    ((GdbWork *)&gGdb)->context.state = GDB_STATE_READY;
    ((GdbWork *)&gGdb)->context.operation = GDB_NONE;
    ((GdbWork *)&gGdb)->context.result = GDB_RESULT_SUCCESS;
    ((GdbWork *)&gGdb)->request.download.callback((void *)buffer, size, param);
}

/* Logs what went wrong with a file, reports it to DWC and returns it as
 * GDB_RESULT_*; the next ones do the same for other requests. */
int DWCi_GdbHandleFileResult(int operation, int fileResult)
{
    int dwcError;
    int result;

    result = DWCi_GdbFileResultToAsyncResult(fileResult, &dwcError);
    if (result != GDB_RESULT_SUCCESS) {
        DWCi_GdbPrintf(1507, str_DWCGdbAsyncResult_d, result);
        DWCi_SetError(dwcError, DWCi_GdbGetRequestResultErrorCode(operation, result));
    }
    return result;
}

int DWCi_GdbHandleStartRequestResult(int operation, int sakeResult)
{
    int dwcError;
    int error;

    error = DWCi_GdbStartRequestResultToError(sakeResult, &dwcError);
    if (error != GDB_ERROR_NONE) {
        DWCi_GdbPrintf(1385, str_DWCGdbError_d, error);
        DWCi_SetError(dwcError, DWCi_GdbGetStartRequestErrorCode(operation, error));
    }
    return error;
}

/* A request has been started. */
void DWCi_GdbSetAsyncStatus(int operation)
{
    gGdb.state = GDB_STATE_IN_ASYNC;
    gGdb.operation = operation;
    gGdb.result = GDB_RESULT_NONE;
}

int DWCi_GdbHandleRequestResult(int operation, int sakeResult)
{
    int dwcError;
    int result;

    result = DWCi_GdbRequestResultToAsyncResult(sakeResult, &dwcError);
    if (result != GDB_RESULT_SUCCESS) {
        DWCi_GdbPrintf(1491, str_DWCGdbAsyncResult_d, result);
        DWCi_SetError(dwcError, DWCi_GdbGetRequestResultErrorCode(operation, result));
    }
    return result;
}

int DWCi_GdbHandleStartupResult(int sakeResult)
{
    int dwcError;
    int error;

    error = DWCi_GdbStartupResultToError(sakeResult, &dwcError);
    if (error != GDB_ERROR_NONE) {
        DWCi_GdbPrintf(1369, str_DWCGdbError_d, error);
        DWCi_SetError(dwcError, DWCi_GdbGetStartRequestErrorCode(GDB_INITIALIZE, error));
    }
    return error;
}
