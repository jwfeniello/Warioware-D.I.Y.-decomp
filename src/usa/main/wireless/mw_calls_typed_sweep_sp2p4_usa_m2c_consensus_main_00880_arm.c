/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpLinkLevel main_0201ebb8_usa_m2c_consensus_sweep_sp2p4_natural
#define WM_GetLinkLevel target_0209eadc
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

int WM_GetLinkLevel(void);

/* The signal strength, 0-3; 0 while the session is off. */
int GetMpLinkLevel(MpMgr *session)
{
    if (session->busy == 0 && session->state == MP_STATE_NONE) {
        return 0;
    }
    return WM_GetLinkLevel();
}
