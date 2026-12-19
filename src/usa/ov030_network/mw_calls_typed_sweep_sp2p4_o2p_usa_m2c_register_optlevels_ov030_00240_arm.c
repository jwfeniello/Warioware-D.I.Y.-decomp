/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ShutdownFriendsMatch ov030_022171ec_usa_m2c_register_sweep_sp2p4_natural_o2p
#define gDwcControl target_02252874
#define gpSetCallback target_0205d4f0
#define gpDestroy target_0205d4a0
#define gpProcess target_0205d4bc
#define CloseStatsConnection target_0206a830
#define gt2CloseSocket target_0206c62c
#define qr2_shutdown target_020711e4
#define ServerBrowserFree target_0207406c
#define DWCi_ShutdownLogin target_0221859c
#define DWCi_ShutdownFriend target_022198dc
#define DWCi_BeginCloseStatsConnection target_0221a7bc
#define DWCi_EndCloseStatsConnection target_0221a7d0
#define DWCi_NNFreeNegotiateList target_0221a9cc
#define DWCi_ShutdownMatch target_0221c724
#define DWCi_ShutdownTransport target_022222dc
/* NAMES END */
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
