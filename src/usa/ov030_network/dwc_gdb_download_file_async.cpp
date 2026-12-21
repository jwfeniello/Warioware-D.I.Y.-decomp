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
