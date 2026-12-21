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
