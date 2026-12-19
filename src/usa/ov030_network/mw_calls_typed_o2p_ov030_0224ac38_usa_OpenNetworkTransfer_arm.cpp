/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GdbDownloadFileAsync ov030_0224ac38_usa_OpenNetworkTransfer
#define DWCi_GdbPrintf target_0224b108
#define DWCi_GdbCheckStateForAsyncProcess target_0224b160
#define gGdbRequest target_022568c0
#define gGdb target_022568b0
#define str_sakeGetFileDownloadURL_failed target_02252384
#define DWCi_GdbHandleStartRequestResult target_0224b920
#define DWC_GetGHTTPDataEx target_02222b50
#define DWCi_GdbDownloadCallback target_0224b70c
#define str_DWC_GetGHTTPDataEx_failed_d target_022523a4
#define DWCi_GdbSetAsyncStatus target_0224bc04
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Downloads a file of the database, over plain HTTP. With a buffer its first
 * 2 KB are kept free (probably for the HTTP client's header). */
extern "C" int DWC_GdbDownloadFileAsync(int fileId, u8 *buffer, int size,
                                        void (*callback)(void *data, int size, void *param), void *param)
{
    extern int target_02076704(void *sake, int fileId, char *url); /* sakeGetFileDownloadURL */
    char url[128];
    int error;
    if (DWCi_GdbCheckStateForAsyncProcess(&error))
        return error;
    GdbRequest *const request = &gGdbRequest;
    request->download.callback = callback;
    if (!target_02076704(gGdb.sake, fileId, url)) {
        DWCi_GdbPrintf(498, str_sakeGetFileDownloadURL_failed);
        return DWCi_GdbHandleStartRequestResult(GDB_DOWNLOAD_FILE, 14);
    }
    int handle = DWC_GetGHTTPDataEx(url, !buffer ? 0 : buffer + 2048, size, 0, DWCi_GdbDownloadCallback, param);
    request->download.handle = handle;
    if (handle < 0) {
        DWCi_GdbPrintf(509, str_DWC_GetGHTTPDataEx_failed_d, handle);
        return GDB_ERROR_GHTTP;
    }
    DWCi_GdbSetAsyncStatus(GDB_DOWNLOAD_FILE);
    return GDB_ERROR_NONE;
}
