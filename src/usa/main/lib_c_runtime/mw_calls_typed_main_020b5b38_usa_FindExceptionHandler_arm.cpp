/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindExceptionHandler main_020b5b38_usa_FindExceptionHandler
#define DecodeUnsignedNumber target_020b4a08
#define DecodeSignedNumber target_020b497c
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
#define CallTerminate target_020b646c
#define HandleUnexpected target_020b5ad8
#define ThrowCatchCompare target_020b64bc
#define IsInSpecification target_020b59a8
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
#define FindExceptionRecord target_020b4af8
#define ReadExceptionActionEntry target_020b66c8
#define SetupExceptionCatchInfo target_020b5d14
/* NAMES END */
typedef unsigned char u8;

struct Frame {
    void *object, *type, *cleanup, *p12, *p16, *spec;
};

struct State {
    void *type, *object, *cleanup;
    Frame *latest;
    void *p16, *p20;
    u8 *base;
    int registers[21];
};

struct Info {
    u8 *start, *record, *action;
    void *p12, *p16, *p20;
};

struct Iter {
    Info info;
    State state;
};

extern "C" u8 *DecodeSignedNumber(u8 *, int *);
extern "C" int GetExceptionActionType(Iter *), NextAction(Iter *);
extern "C" void ExecuteUnwindActions(State *, Info *, u8 *),
    RestoreExceptionContextAndJump(State *, Info *, u8 *);
extern "C" void FindExceptionRecord(void *, Info *), CallTerminate(),
    ReadExceptionActionEntry(State *, Info *), SetupExceptionCatchInfo(State *, int, int),
    HandleUnexpected(State *, Info *, void *, u8 *);
extern "C" u8 *target_020b5b38(State *, Info *, int *), *DecodeUnsignedNumber(u8 *, unsigned *);
extern "C" int ThrowCatchCompare(void *, void *, int *), IsInSpecification(void *, void *);

extern "C" u8 *FindExceptionHandler(State *state, Info *info, int *adjustment) {
    Iter it;
    it.info = *info;
    it.state = *state;
    int op = GetExceptionActionType(&it);
    for (;;) {
        switch (op) {
        case 12: {
            u8 *p = it.info.action;

            struct Catch {
                void *type;
                unsigned jump;
                int offset;
            } d;

            d.type = (void *)((unsigned)p[1] | ((unsigned)p[2] << 8) | ((unsigned)p[3] << 16) |
                              ((unsigned)p[4] << 24));
            u8 *next = DecodeUnsignedNumber(p + 5, &d.jump);
            DecodeSignedNumber(next, &d.offset);
            if (!ThrowCatchCompare(state->type, d.type, adjustment))
                break;
            goto found;
        }
        case 15: {
            struct Allowed {
                unsigned count, jump;
                int offset;
                u8 *types;
            } d;

            u8 *p = DecodeUnsignedNumber(it.info.action + 1, &d.count);
            p = DecodeUnsignedNumber(p, &d.jump);
            d.types = DecodeSignedNumber(p, &d.offset);
            if (!IsInSpecification(state->type, &d))
                HandleUnexpected(state, info, &d, it.info.action);
            break;
        }
        case 1:
        case 14:
        default:
            CallTerminate();
            goto found;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        }
        op = NextAction(&it);
    }
found:
    return it.info.action;
}
