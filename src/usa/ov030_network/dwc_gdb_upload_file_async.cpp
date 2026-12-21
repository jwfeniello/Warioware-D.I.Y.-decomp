#include "wwdiy/dwc_move.h"

/* Uploads a file to the database, over plain HTTP, under `name` ("data"
 * without one). Its number will be written to *fileId. */
extern "C" int DWC_GdbUploadFileAsync(const void *data, int size, const char *name, int *fileId)
{
    extern int target_02076770(void *sake, char *url); /* sakeGetFileUploadURL */
    int error;
    char url[128];
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->upload.fileId = fileId;
    if (!target_02076770(gGdb.sake, url)) {
        DWCi_GdbPrintf(547, str_sakeGetFileUploadURL_failed);
        return DWCi_GdbHandleStartRequestResult(GDB_UPLOAD_FILE, 14);
    }
    DWC_GHTTPNewPost(&request->upload.post);
    if (!request->upload.post) {
        DWCi_GdbPrintf(553, str_DWC_GHTTPNewPost_failed);
        return GDB_ERROR_GHTTP;
    }
    if (!ghttpPostAddFileFromMemoryA(request->upload.post, name ? name : str_data_02252400, data, size,
                                     name ? name : str_data_02252400, 0)) {
        DWCi_GdbPrintf(564, str_ghttpPostAddFileFromMemory_failed);
        return DWCi_GdbHandleStartRequestResult(GDB_UPLOAD_FILE, 2);
    }
    int handle = DWC_PostGHTTPData(url, &request->upload.post, DWCi_GdbUploadCallback, 0);
    request->upload.handle = handle;
    if (handle < 0) {
        DWCi_GdbPrintf(571, str_DWC_PostGHTTPData_failed_d, handle);
        return GDB_ERROR_GHTTP;
    }
    DWCi_GdbSetAsyncStatus(GDB_UPLOAD_FILE);
    return GDB_ERROR_NONE;
}
