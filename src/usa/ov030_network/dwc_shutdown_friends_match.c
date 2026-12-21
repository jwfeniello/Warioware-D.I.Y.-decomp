#include "wwdiy/dwc_core.h"

void gpDestroy();
void gpProcess();
void gpSetCallback();
void CloseStatsConnection();        /* closes the statistics connection */
void gt2CloseSocket();        /* closes the GT2 socket */
void qr2_shutdown();
void ServerBrowserFree();        /* frees the server browser */
void DWCi_ShutdownLogin();
void DWCi_ShutdownFriend();
void DWCi_BeginCloseStatsConnection();
void DWCi_EndCloseStatsConnection();
void DWCi_NNFreeNegotiateList();
void DWCi_ShutdownMatch();
void DWCi_ShutdownTransport();
extern DwcControl *gDwcControl;

/* Ends the friends match service: all GameSpy objects, then each part. */
void DWC_ShutdownFriendsMatch(void) {
    if (gDwcControl == NULL) {
        return;
    }
    if (gDwcControl->match.qr2 != 0) {
        qr2_shutdown();
        gDwcControl->match.qr2 = 0;
    }
    gDwcControl->match.qr2ShutdownFlag = 0;
    if (gDwcControl->match.serverBrowser != 0) {
        ServerBrowserFree();
        gDwcControl->match.serverBrowser = 0;
    }
    DWCi_NNFreeNegotiateList();
    DWCi_BeginCloseStatsConnection();
    CloseStatsConnection();
    DWCi_EndCloseStatsConnection();
    if (gDwcControl->gpConnection != 0) {
        gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_ERROR, NULL, 0);
        gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_MESSAGE, NULL, 0);
        gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_REQUEST, NULL, 0);
        gpSetCallback(&gDwcControl->gpConnection, GP_CALLBACK_BUDDY_STATUS, NULL, 0);
        gpProcess(&gDwcControl->gpConnection);
        gpDestroy(&gDwcControl->gpConnection);
        gDwcControl->gpConnection = 0;
    }
    DWCi_ShutdownLogin();
    DWCi_ShutdownFriend();
    DWCi_ShutdownMatch();
    DWCi_ShutdownTransport();
    if (gDwcControl->gt2Socket != 0) {
        gt2CloseSocket();
        gDwcControl->gt2Socket = 0;
    }
    gDwcControl = NULL;
}
