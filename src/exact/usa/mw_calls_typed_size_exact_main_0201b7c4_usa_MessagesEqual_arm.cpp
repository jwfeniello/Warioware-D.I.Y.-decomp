/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MessagesEqual main_0201b7c4_usa_MessagesEqual
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern "C" void MpAssertFailed(int line);

/* payload views: words at 0x04/0x08/0x0C, bytes at 0x08 and 0x0C */
#define WORD(r, i) ((r)->u.words[i])
#define BYTE8(r) ((r)->u.bytes[4])
#define BYTEC(r) ((r)->u.bytes[8])

/* Whether two records are the same message: same kind, same AID and the
 * same fields for that kind (the fields EncodeRecordBlock sends). */
extern "C" int MessagesEqual(MpRecord *a, MpRecord *b) {
    if (a->kind != b->kind || a->aid != b->aid)
        return 0;
    switch (a->kind) {
    case 1:
        return a->u.bytes[0] == b->u.bytes[0];
    case 2:
        return 1;
    case MP_RECORD_PEER_STATE:
        return a->u.peer.aid == b->u.peer.aid && (unsigned char)a->u.peer.state == (unsigned char)b->u.peer.state &&
               a->u.peer.value == b->u.peer.value;
    case MP_RECORD_OPEN:
        return WORD(a, 0) == WORD(b, 0) && BYTE8(a) == BYTE8(b);
    case MP_RECORD_CLOSE:
        return WORD(a, 0) == WORD(b, 0);
    case MP_RECORD_CLAIM:
        return WORD(a, 0) == WORD(b, 0);
    case MP_RECORD_REJECT:
        return WORD(a, 0) == WORD(b, 0);
    case 8:
        return WORD(a, 0) == WORD(b, 0) && BYTE8(a) == BYTE8(b) && WORD(a, 2) == WORD(b, 2);
    case 9:
        return WORD(a, 0) == WORD(b, 0) && WORD(a, 1) == WORD(b, 1) && BYTEC(a) == BYTEC(b);
    case 10:
        return WORD(a, 0) == WORD(b, 0) && WORD(a, 1) == WORD(b, 1) && BYTEC(a) == BYTEC(b);
    default:
        MpAssertFailed(3072);
        return 0;
    }
}
