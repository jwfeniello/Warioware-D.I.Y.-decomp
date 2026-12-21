/* GameSpy qr2 key check; serverbrowsing: the query engine's frame work and
 * the callbacks of the shared string table. */
#include "wwdiy/net_stack.h"

int gsifree();
int FIFOClear();
int ProcessIncomingReplies();
int TimeoutOldQueries();
int QueueNextQueries();
int sb_server_StringHash();
int strcasecmp();
int strcmp();

/* Names of the registered keys by number. */
extern char *gQr2RegisteredKeyList[];
#define KEY_COUNTRY 31
#define KEY_REGION 32

/* Compares two shared strings, ignoring case. */
void RefStringCompare(SBRefString *left, SBRefString *right) {
    strcasecmp(left->text, right->text);
}

/* 1 for the keys "country" and "region", which the master
 * server fills in. */
int qr2_internal_is_master_only_key(char *name) {
    if ((strcmp(name, gQr2RegisteredKeyList[KEY_COUNTRY]) == 0) || (strcmp(name, gQr2RegisteredKeyList[KEY_REGION]) == 0)) {
        return 1;
    }
    return 0;
}

/* Frees the text of a shared string. */
void RefStringFree(SBRefString *string) {
    gsifree(string->text);
}

/* Hash of a shared string (the hash and its range are passed on). */
void RefStringHash(SBRefString *string) {
    sb_server_StringHash(string->text);
}

/* Per-frame work of the query engine: reads answers, drops servers that do
 * not answer, asks the next ones, and reports when nothing is left to do. */
void SBQueryEngineThink(SBQueryEngine *engine) {
    if (engine->queryList.count == 0) {
        return;
    }
    ProcessIncomingReplies(engine, 0);
    TimeoutOldQueries(engine);
    if (engine->pendingList.count > 0) {
        QueueNextQueries(engine);
    }
    if (engine->queryList.count != 0) {
        return;
    }
    engine->callback(engine, SB_ENGINE_IDLE, 0, engine->instance);
}

/* Forgets all queries, sent or not. */
void SBEngineHaltUpdates(SBQueryEngine *engine) {
    FIFOClear(&engine->pendingList);
    FIFOClear(&engine->queryList);
}
