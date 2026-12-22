#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
int GetMpError();          /* MpMgr.error */
unsigned int CountMpConnections();    /* systems in the session, this one too */

/* Whether the partner has left the session: the host ended it (error 4), or
 * nobody else is connected. */
int IsPartnerGone(void) {
    void *session;

    session = gMpMgr;
    if ((GetMpError(session) == 4) || (CountMpConnections(session) < 2U)) {
        return 1;
    }
    return 0;
}

/* The key of the session for the beacon (enum CenterLinkKey): players find
 * each other only on the same screen. */
int GetLinkKey(CenterScene *scene) {
    int connection;
    int key;

    connection = scene->connection;
    key = 0;
    switch (connection) {
    case CENTER_CONNECTION_WFC:
        key = CENTER_LINK_KEY_FRIEND;

    default:
        return key;
    case CENTER_CONNECTION_WII:
        return CENTER_LINK_KEY_WII;
    case CENTER_CONNECTION_DS:
        return CENTER_LINK_KEY_DS;
    }
}
