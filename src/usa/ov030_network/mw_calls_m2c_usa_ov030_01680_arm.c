/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_memclr ov030_0224728c_usa_m2c
#define NHTTPi_strcmp ov030_0224720c_usa_m2c
#define NHTTPi_strlen ov030_02247280_usa_m2c
#define nd_nhttpCleanupCallback ov030_022493e0_usa_m2c
#define DWCi_NdCleanupAsync ov030_02249424_usa_m2c
#define gNd target_02256694
#define MI_CpuFill8 target_0209561c
#define STD_CompareString target_020a674c
#define STD_GetStringLength target_020a6724
#define DWCi_Ndi_freeAttr target_02248d80
#define DWCi_Ndi_freeLockGlobal target_0224a5c8
#define DWCi_Ndi_freeHttpCallback target_0224a61c
#define NHTTP_CleanupAsync target_022459f8
/* NAMES END */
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
