/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefStringCompare main_02073634_usa_m2c
#define qr2_internal_is_master_only_key main_020729d0_usa_m2c
#define RefStringFree main_02073648_usa_m2c
#define RefStringHash main_02073624_usa_m2c
#define SBQueryEngineThink main_020735a4_usa_m2c
#define SBEngineHaltUpdates main_02073094_usa_m2c
#define FIFOClear target_02072db8
#define strcmp target_020ab570
#define gQr2RegisteredKeyList target_020c6b8c
#define gsifree target_0205122c
#define ProcessIncomingReplies target_02073340
#define TimeoutOldQueries target_020734d4
#define QueueNextQueries target_02073564
#define sb_server_StringHash target_02073ec0
#define strcasecmp target_020b1754
/* NAMES END */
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
