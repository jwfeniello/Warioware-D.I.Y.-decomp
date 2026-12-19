/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMostRecentException main_020b5854_usa_FindMostRecentException
#define DecodeSignedNumber target_020b497c
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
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

extern "C" Frame *FindMostRecentException(State *state, Info *info) {
    Iter it;
    it.info = *info;
    it.state = *state;
    int op = GetExceptionActionType(&it);
    while (true) {
        switch (op) {
        case 13:
            break;
        case 1:
        case 14:
        default:
            return 0;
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
        case 12:
        case 15:
        case 16:
        case 17:
        case 18:
            op = NextAction(&it);
            continue;
        }
        break;
    }
    int offset;
    DecodeSignedNumber(it.info.action + 1, &offset);
    Frame *f = (Frame *)(it.state.base + offset);
    state->type = f->type;
    state->object = f->object;
    state->cleanup = 0;
    state->latest = f;
    return f;
}
