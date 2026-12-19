/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbUploadFileAsync ov030_0224ad2c_usa_OpenNamedNetworkTransfer
#define DWCi_GdbPrintf target_0224b108
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define str_data_02252400 target_02252400
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define gGdb target_022568b0
#define str_sakeGetFileUploadURL_failed target_022523c4
#define DWC_GHTTPNewPost target_022228b8
#define str_DWC_GHTTPNewPost_failed target_022523e4
#define ghttpPostAddFileFromMemoryA target_0205a488
#define str_ghttpPostAddFileFromMemory_failed target_02252408
#define DWC_PostGHTTPData target_022228dc
#define DWCi_GdbUploadCallback target_0224b5dc
#define str_DWC_PostGHTTPData_failed_d target_0225242c
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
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
