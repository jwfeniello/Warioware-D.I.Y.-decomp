#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define nd_nhttpCleanupCallback_ target_022493e0
void nd_nhttpCleanupCallback_(void);

void NHTTPi_memclr(void *dest, int size)
{
    MI_CpuFill8(dest, 0, size);
}

int NHTTPi_strcmp(const char *left, const char *right)
{
    return STD_CompareString(left, right);
}

int NHTTPi_strlen(const char *text)
{
    return STD_GetStringLength(text);
}

/* The HTTP client has ended: frees the download client's own memory. */
void nd_nhttpCleanupCallback(void)
{
    DWCi_Ndi_freeAttr();
    DWCi_Ndi_freeLockGlobal();
    DWCi_Ndi_freeHttpCallback();
    gNd.free(gNd.token);
    gNd.free(gNd.url);
    gNd.cleanedUp();
}

/* Ends the download client; calls `cleanedUp` when that is done. */
void DWCi_NdCleanupAsync(void (*cleanedUp)(void))
{
    gNd.running = 0;
    gNd.cleanedUp = cleanedUp;
    NHTTP_CleanupAsync(nd_nhttpCleanupCallback_);
}
