/* GameSpy serverbrowsing: the table of shared strings, and calls of the
 * server browser. */
#include "wwdiy/net_stack.h"

int TableFree();
int SBEngineHaltUpdates();
int sb_server_StringHash();
int SBServerListDisconnect();
int SBSendMessageToServer();
int SBSendNatNegotiateCookieToServer();
extern SBGlobals gSBGlobals;
void *TableNew2();
int TableCount();
int nonport_inet_addr();
int RefStringCompare();
void RefStringHash();
void RefStringFree();

/* 1 if the server told its address inside its own network. */
int SBServerHasPrivateAddress(SBServer *server) {
    if ((server->flags & SB_FLAG_HAS_PRIVATE_IP) == SB_FLAG_HAS_PRIVATE_IP) {
        return 1;
    }
    return 0;
}

/* Frees the table of shared strings once it is empty. */
void SBRefStrHashCleanup(void) {
    if (gSBGlobals.refStringTable == 0) {
        return;
    }
    if (TableCount() != 0) {
        return;
    }
    TableFree(gSBGlobals.refStringTable);
    gSBGlobals.refStringTable = 0;
}

/* The table of shared strings, made on first use. */
void *SBRefStrHash(void) {
    if (gSBGlobals.refStringTable == 0) {
        gSBGlobals.refStringTable =
            TableNew2(sizeof(SBRefString), 100, 2, RefStringHash, RefStringCompare, RefStringFree);
    }
    return gSBGlobals.refStringTable;
}

/* Hash of a server's key (the hash and its range are passed on). */
void KeyValHashKey(SBKeyValuePair *pair) {
    sb_server_StringHash(pair->key);
}

/* Stops all queries and leaves the master server. */
void ServerBrowserHalt(SBServerBrowser *browser) {
    SBServerListDisconnect(&browser->list);
    SBEngineHaltUpdates(&browser->engine);
}

/* 1 for the stand-in that means "no server". */
int SBIsNullServer(SBServer *server) {
    if (server == gSBGlobals.nullServer) {
        return 1;
    }
    return 0;
}

/* Has the master server pass a NAT negotiation cookie to the host at `ip`
 * (text) and `port`. */
void ServerBrowserSendNatNegotiateCookieToServerA(SBServerBrowser *browser, char *ip, int port, int cookie) {
    SBSendNatNegotiateCookieToServer(&browser->list, nonport_inet_addr(ip), (u16)((u8)(port >> 8) | ((port << 8) & 0xFF00)),
                                     cookie);
}

/* Has the master server pass a message to the host at `ip` and `port`. */
void ServerBrowserSendMessageToServerA(SBServerBrowser *browser, char *ip, int port, u8 *data, int length) {
    SBSendMessageToServer(&browser->list, nonport_inet_addr(ip), (u16)((u8)(port >> 8) | ((port << 8) & 0xFF00)), data,
                          length);
}
