#include "wwdiy/dwc_move.h"

/* Starts the download client: the server's address, the login token, the game
 * code (4 characters) and the password (16), and what every request sends
 * along. Returns 0 on failure, gNd.error tells why. */
extern "C" int DWCi_NdStartup(NetAlloc alloc, NetFree free, const char *url, const char *token,
                              const char *gameCode, const char *password, NdCallback callback)
{
    gNd.alloc = alloc;
    gNd.free = free;
    gNd.callback = callback;
    gNd.error = ND_ERROR_NONE;
    gNd.attrs[0] = 0;
    gNd.attrs[1] = 0;
    gNd.attrs[2] = 0;
    gNd.hasApInfo = 0;
    gNd.requestId = -1;
    gNd.token = 0;
    gNd.url = 0;
    DWCi_Ndi_getMacAddress(gNdMacAddressText);
    DWCi_Ndi_getUserAgent(gNdUserAgent);
    gNd.url = nd_strAlloc(url);
    if (!gNd.url)
        goto noMemory;
    gNd.token = nd_strAlloc(token);
    if (!gNd.token)
        goto noMemory;
    gNdGameCodeText[DWCi_Ndi_encodeBASE64(gNdGameCodeText, gameCode, 4)] = 0;
    gNdPasswordText[DWCi_Ndi_encodeBASE64(gNdPasswordText, password, 16)] = 0;
    if (DWCi_Ndi_initHttpCallback() && DWCi_Ndi_initLockGlobal()) {
        if (NHTTP_Startup(alloc, free, 10)) {
            gNd.hasApInfo = DWCi_Ndi_getApInfo(gNdApInfoText);
            gNd.running = 1;
            return 1;
        }
        DWCi_Ndi_freeLockGlobal();
    }
    gNd.free(gNd.token);
    gNd.free(gNd.url);
    gNd.error = ND_ERROR_SYSTEM;
    return 0;
noMemory:
    if (gNd.token)
        gNd.free(gNd.token);
    if (gNd.url)
        gNd.free(gNd.url);
    gNd.error = ND_ERROR_MEMORY;
    return 0;
}
