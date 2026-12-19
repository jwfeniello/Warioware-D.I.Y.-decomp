/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DynamicCast main_020b6384_usa_DynamicCast
#define DynamicCastSearch target_020b6154
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
#define FindExceptionRecord target_020b4af8
#define CallTerminate target_020b646c
#define ReadExceptionActionEntry target_020b66c8
#define SetupExceptionCatchInfo target_020b5d14
#define HandleUnexpected target_020b5ad8
#define FindExceptionHandler target_020b5b38
#define DecodeUnsignedNumber target_020b4a08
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

extern "C" int GetExceptionActionType(Iter *), NextAction(Iter *);
extern "C" void ExecuteUnwindActions(State *, Info *, u8 *),
    RestoreExceptionContextAndJump(State *, Info *, u8 *);
extern "C" void FindExceptionRecord(void *, Info *), CallTerminate(),
    ReadExceptionActionEntry(State *, Info *), SetupExceptionCatchInfo(State *, int, int),
    HandleUnexpected(State *, Info *, void *, u8 *);
extern "C" u8 *FindExceptionHandler(State *, Info *, int *),
    *DecodeUnsignedNumber(u8 *, unsigned *);
extern "C" int ThrowCatchCompare(void *, void *, int *), IsInSpecification(void *, void *);

struct Search {
    void *object, *from, *to, *cross;
    bool crossPublic, crossAmbig, basePublic;
    void *down;
    bool downPublic, downAmbig;
    void *last;
    bool found, active;
};

extern "C" void DynamicCastSearch(void *, void *, Search *);

extern "C" void *DynamicCast(u8 *object, void *from, void *to, int) {
    int *prefix = *(int **)object - 2;
    if (!prefix[1])
        return 0;
    Search q;
    q.object = object;
    q.from = from;
    q.to = to;
    q.cross = 0;
    q.crossPublic = false;
    q.crossAmbig = false;
    q.basePublic = false;
    q.down = 0;
    q.downPublic = false;
    q.downAmbig = false;
    q.last = 0;
    q.found = false;
    q.active = true;
    DynamicCastSearch(object + prefix[0], (void *)prefix[1], &q);
    if (q.down && q.downPublic && !q.downAmbig)
        return q.down;
    if (q.cross && q.crossPublic && q.basePublic && !q.crossAmbig)
        return q.cross;
    return 0;
}
