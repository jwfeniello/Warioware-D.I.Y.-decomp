/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Svl_Cleanup ov030_02213a8c_usa_m2c_verified_sweep_sp2p4_natural
#define gSvlWork target_022527f8
#define str_FREE_intwork target_0224f958
#define DWC_Http_Destroy target_02211974
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_FREE_intwork[];
extern s32 DWC_Http_Destroy();
extern SvlWork *gSvlWork;

void DWC_Svl_Cleanup(void) {
    if (gSvlWork == NULL) {
        return;
    }
    DWC_Http_Destroy(&gSvlWork->http);
    gSvlWork->release(str_FREE_intwork, gSvlWork, 0);
    gSvlWork = NULL;
}
