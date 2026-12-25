#include "wwdiy/dwc_move.h"

extern "C" {
void *ghttpGetHeaders(int handle);                       /* the header of an HTTP answer */
int target_0207682c(void *header, int *fileResult);      /* sakeGetFileResultFromHeaders */
int target_02076870(void *header, int *fileId);          /* sakeGetFileIdFromHeaders */
}

/* The upload is over: takes the file's number from the answer's header. */
extern "C" void DWCi_GdbUploadCallback(const char *buffer, int size, int error, void *param)
{
    *(volatile int *)&gGdb.state = GDB_STATE_READY;
    gGdb.operation = GDB_NONE;
    if (error) {
        DWCi_GdbPrintf(1243, str_file_upload_failed_d, error);
        gGdb.result = GDB_RESULT_GHTTP;
        return;
    }
    GdbRequest *request = &gGdbRequest;
    int fileResult;
    if (!target_0207682c(ghttpGetHeaders(request->upload.handle), &fileResult)) {
        DWCi_GdbPrintf(1252, str_failed_to_find_Sake_File_Result_header);
        gGdb.result = DWCi_GdbHandleRequestResult(GDB_UPLOAD_FILE, 22);
        return;
    }
    if (fileResult) {
        DWCi_GdbPrintf(1258, str_failed_to_upload_file_Sake_File_Result_d, fileResult);
        gGdb.result = DWCi_GdbHandleFileResult(GDB_UPLOAD_FILE, fileResult);
        return;
    }
    if (!target_02076870(ghttpGetHeaders(request->upload.handle), request->upload.fileId)) {
        DWCi_GdbPrintf(1264, str_unable_to_parse_Sake_File_Id_header);
        gGdb.result = DWCi_GdbHandleRequestResult(GDB_UPLOAD_FILE, 22);
        return;
    }
    gGdb.result = GDB_RESULT_SUCCESS;
}
