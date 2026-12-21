#include "wwdiy/multiplayer_calls.h"

/* The session is idle again: if its end was asked for (field23C5 for a
 * parent, field23C6 for a child; `force` ends both), it is no longer a
 * parent or a child. */
void EndMpModes(MpMgr *session, int force)
{
    if (force != 0) {
        session->field23C5 = 1;
        session->field23C6 = 1;
    }
    if (session->field23C5 != 0 && session->parentMode != 0) {
        session->parentMode = 0;
    }
    session->field23C5 = 0;
    if (session->field23C6 != 0 && session->childMode != 0) {
        session->childMode = 0;
    }
    session->field23C6 = 0;
}
