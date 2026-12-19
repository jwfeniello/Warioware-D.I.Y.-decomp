/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_NdCancelAsync ov030_0224944c_usa_m2c_consensus_sweep_sp2p4_natural
#define DWCi_Ndi_prepareHttpCallback target_0224a620
#define DWCi_Ndi_lockGlobal target_0224a5cc
#define gNdRequestId target_022566b8
#define DWCi_Ndi_unlockGlobal target_0224a5e0
#define NHTTP_CancelRequestAsync target_02246bd0
#define DWCi_Ndi_unprepareHttpCallback target_0224a668
/* NAMES END */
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
