/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Netcheck_Destroy ov030_02212640_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gNetcheck target_02252768
#define str_FREE_DWChttp target_0224f760
#define str_FREE_DWCnetcheck_body_302 target_0224f770
#define str_FREE_DWCnetcheck_body_wayport target_0224f78c
#define str_FREE_DWCnetcheck target_0224f7ac
#define DWC_Auth_Destroy target_0220ffec
#define DWC_Http_Destroy target_02211974
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_FREE_DWChttp[];
extern char str_FREE_DWCnetcheck_body_302[];
extern char str_FREE_DWCnetcheck_body_wayport[];
extern char str_FREE_DWCnetcheck[];
extern Netcheck gNetcheck;
s32 DWC_Auth_Destroy(void);
void DWC_Http_Destroy(HttpWork *);

/* Frees the connection test and the authentication it made. */
void DWC_Netcheck_Destroy(void) {
    DwcFree release;
    void *redirectBody;
    void *wayportBody;

    release = gNetcheck.work->param.release;
    if (gNetcheck.http != NULL) {
        DWC_Http_Destroy(gNetcheck.http);
        release(str_FREE_DWChttp, gNetcheck.http, 0);
        gNetcheck.http = NULL;
    }
    DWC_Auth_Destroy();
    if (gNetcheck.work == NULL) {
        return;
    }
    redirectBody = gNetcheck.work->redirectBody;
    if (redirectBody != NULL) {
        release(str_FREE_DWCnetcheck_body_302, redirectBody, 0);
        gNetcheck.work->redirectBody = NULL;
    }
    wayportBody = gNetcheck.work->wayportBody;
    if (wayportBody != NULL) {
        release(str_FREE_DWCnetcheck_body_wayport, wayportBody, 0);
        gNetcheck.work->wayportBody = NULL;
    }
    release(str_FREE_DWCnetcheck, gNetcheck.work, 0);
    gNetcheck.work = NULL;
}
