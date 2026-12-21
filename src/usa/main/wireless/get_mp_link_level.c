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
