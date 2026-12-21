#include "wwdiy/dwc_move.h"

/* Cancels the running request. Returns 0 when there is none. */
int DWCi_NdCancelAsync(void)
{
    int id;

    if (DWCi_Ndi_prepareHttpCallback() == 0) {
        DWCi_Ndi_lockGlobal();
        id = gNdRequestId;
        DWCi_Ndi_unlockGlobal();
        return NHTTP_CancelRequestAsync(id);
    }
    DWCi_Ndi_unprepareHttpCallback();
    return 0;
}
