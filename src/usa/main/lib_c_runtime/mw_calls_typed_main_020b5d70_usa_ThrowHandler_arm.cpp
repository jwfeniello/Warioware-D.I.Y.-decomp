/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ThrowHandler main_020b5d70_usa_ThrowHandler
#define CallTerminate target_020b646c
#define DecodeSignedNumber target_020b497c
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
#define FindExceptionRecord target_020b4af8
#define ReadExceptionActionEntry target_020b66c8
#define SetupExceptionCatchInfo target_020b5d14
#define FindMostRecentException target_020b5854
#define FindExceptionHandler target_020b5b38
#define DecodeUnsignedNumber target_020b4a08
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
#define HandleUnexpected target_020b5ad8
#define ThrowCatchCompare target_020b64bc
#define IsInSpecification target_020b59a8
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
extern "C" Frame *FindMostRecentException(State *, Info *);
extern "C" u8 *FindExceptionHandler(State *, Info *, int *),
    *DecodeUnsignedNumber(u8 *, unsigned *);
extern "C" int ThrowCatchCompare(void *, void *, int *), IsInSpecification(void *, void *);

extern "C" void ThrowHandler(State *state) {
    Info info;
    FindExceptionRecord(state->p16, &info);
    if (!info.record)
        CallTerminate();
    ReadExceptionActionEntry(state, &info);
    if (state->type)
        state->latest = 0;
    else {
        state->latest = FindMostRecentException(state, &info);
        if (!state->latest)
            CallTerminate();
    }
    int adjustment;
    u8 *p = FindExceptionHandler(state, &info, &adjustment);

    struct Decoded {
        unsigned type, jump;
        int offset;
    } d;

    d.type =
        (unsigned)p[1] | ((unsigned)p[2] << 8) | ((unsigned)p[3] << 16) | ((unsigned)p[4] << 24);
    u8 *next = DecodeUnsignedNumber(p + 5, &d.jump);
    DecodeSignedNumber(next, &d.offset);
    ExecuteUnwindActions(state, &info, p);
    SetupExceptionCatchInfo(state, d.offset, adjustment);
    RestoreExceptionContextAndJump(state, &info, info.start + d.jump);
}
