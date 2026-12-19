/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SBFreeDeadList main_0207446c_usa_m2c
#define ServerBrowserGetServer main_02074314_usa_m2c
#define SBServerListCleanup main_02074e7c_usa_m2c
#define IncomingListParseServer main_02075420_usa_m2c
#define ArrayFree target_0204f7b8
#define SBRefStrHashCleanup target_020736bc
#define SBServerFree target_020736fc
#define SBServerListAppendServer target_0207432c
#define SBServerListNth target_02074458
#define SBServerListClear target_020744c4
#define SBServerListDisconnect target_02074e18
#define ParseServerIPPort target_020750d8
#define gSBTerminatorAddress target_020c7020
#define ServerSizeForFlags target_02074f50
#define FullRulesPresent target_02074f7c
#define AllKeysPresent target_02075000
#define ParseServer target_02075148
#define SBServerGetNext target_02073920
#define SBAllocServer target_02073f78
#define SBIsNullServer target_02074050
#define memcmp target_020a8d1c
/* NAMES END */
/* GameSpy serverbrowsing: the list of servers and what the master server
 * sends about each. */
#include "wwdiy/net_stack.h"

int ArrayFree();
int SBRefStrHashCleanup();
int SBServerFree();
int SBServerListAppendServer();
int SBServerListNth();
int SBServerListClear();
int SBServerListDisconnect();
int ParseServerIPPort();
extern u8 gSBTerminatorAddress[];
extern int ServerSizeForFlags();
extern int FullRulesPresent();
extern int AllKeysPresent();
extern int ParseServer();
SBServer *SBServerGetNext();
SBServer *SBAllocServer();
int SBIsNullServer();
int memcmp();

/* What IncomingListParseServer returns when it used no bytes. */
#define SB_PARSE_INCOMPLETE 0
#define SB_PARSE_LAST_SERVER (-1)
#define SB_PARSE_NO_MEMORY (-2)

/* Frees the servers that were removed from the list. */
void SBFreeDeadList(SBServerList *list) {
    SBServer *server;
    SBServer *next;

    next = list->deadList;
    if (next == 0) {
        return;
    }
    server = next;
    if (next != 0) {
        do {
            next = SBServerGetNext(next);
            SBServerFree(&server);
            server = next;
        } while (next != 0);
    }
    list->deadList = 0;
}

/* Server number `index` of the list (the result is passed on). */
void ServerBrowserGetServer(SBServerBrowser *browser) {
    SBServerListNth(&browser->list);
}

/* Leaves the master server and frees everything the list holds. */
void SBServerListCleanup(SBServerList *list) {
    SBServerListDisconnect();
    SBServerListClear(list);
    SBRefStrHashCleanup(list);
    if (list->servers != 0) {
        ArrayFree();
    }
    list->servers = 0;
}

/* Reads one server from the bytes received and adds it to the list. Returns
 * the number of bytes used, or one of SB_PARSE_*: more bytes are needed, the
 * address that ends the list came, or the server could not be allocated. */
int IncomingListParseServer(SBServerList *list, u8 *data, int length) {
    u32 ip;
    u16 port;
    int fixedSize;
    int used;
    SBServer *server;
    u8 flags;

    if (length < 1) {
        return SB_PARSE_INCOMPLETE;
    }
    flags = *data;
    fixedSize = ServerSizeForFlags(flags);
    if (length < fixedSize) {
        return SB_PARSE_INCOMPLETE;
    }
    if ((flags & SB_FLAG_HAS_KEYS) && (AllKeysPresent(list, data + fixedSize, length - fixedSize) == 0)) {
        return SB_PARSE_INCOMPLETE;
    }
    if ((flags & SB_FLAG_HAS_FULL_RULES) && (FullRulesPresent(data + fixedSize, length - fixedSize) == 0)) {
        return SB_PARSE_INCOMPLETE;
    }
    if (memcmp(data + 1, gSBTerminatorAddress, 4) == 0) {
        return SB_PARSE_LAST_SERVER;
    }
    ParseServerIPPort(list, data, length, &ip, &port);
    server = SBAllocServer(list, ip, port);
    if (SBIsNullServer() != 0) {
        return SB_PARSE_NO_MEMORY;
    }
    used = ParseServer(list, server, data, length, 1);
    SBServerListAppendServer(list, server);
    return used;
}
