/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GdbUploadCallback ov030_0224b5dc_usa_GameDatabasePostCallback
#define gGdb target_022568b0
#define DWCi_GdbPrintf target_0224b108
#define ghttpGetHeaders target_0205a414
#define DWCi_GdbHandleRequestResult target_0224bb54
#define str_file_upload_failed_d target_02252630
#define gGdbRequest target_022568c0
#define str_failed_to_find_Sake_File_Result_header target_0225264c
#define str_failed_to_upload_file_Sake_File_Result_d target_02252674
#define DWCi_GdbHandleFileResult target_0224bbac
#define str_unable_to_parse_Sake_File_Id_header target_022526a4
/* NAMES END */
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
    if (target_02076870(ghttpGetHeaders(request->upload.handle), request->upload.fileId)) {
        gGdb.result = GDB_RESULT_SUCCESS;
        return;
    }
    DWCi_GdbPrintf(1264, str_unable_to_parse_Sake_File_Id_header);
    gGdb.result = DWCi_GdbHandleRequestResult(GDB_UPLOAD_FILE, 22);
}
