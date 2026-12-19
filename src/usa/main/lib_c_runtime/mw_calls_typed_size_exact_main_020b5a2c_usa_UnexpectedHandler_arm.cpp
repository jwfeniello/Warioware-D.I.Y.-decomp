/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnexpectedHandler main_020b5a2c_usa_UnexpectedHandler
#define DecodeUnsignedNumber target_020b4a08
#define IsInSpecification target_020b59a8
#define CallUnexpected target_020b6484
#define CallTerminate target_020b646c
#define DecodeSignedNumber target_020b497c
#define ThrowException target_020b67e8
#define DoNothing_020b5ad4 target_020b5ad4
#define UnexpectedHandler_data_020c8750 target_020c8750
#define str_std_bad_exception target_020c875c
#define str_std_exception_std_bad_exception target_020c8774
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void CallUnexpected(void);   /* unexpected */
void CallTerminate(void);   /* terminate */
const char *DecodeUnsignedNumber(const char *p, u32 *out);
u32 DecodeSignedNumber(const char *p, u32 *out);
int IsInSpecification(void *typeinfo, void *spec);
void ThrowException(void *throwtype, void *object, void *dtor);
void DoNothing_020b5ad4(void *);
extern u8 UnexpectedHandler_data_020c8750[]; /* bad_exception vtable */
extern u8 str_std_bad_exception[]; /* bad_exception catch type */
extern u8 str_std_exception_std_bad_exception[]; /* bad_exception throw type */
}

struct CatchInfo {
    void *location;
    void *typeinfo;
    void *dtor;
    void *sublocation;
    long pointercopy;
    void *stacktop;
};

struct ExceptionSpec {
    u32 count;
    u32 flags;
    u32 offset;
    u32 types;
};

struct BadException {
    void *vtable;
};

// MSL __unexpected: call unexpected(); if it throws, rethrow when the new
// exception matches the specification, or throw bad_exception when that is
// allowed; otherwise terminate().
extern "C" void UnexpectedHandler(CatchInfo *info) {
    const char *unexp = (const char *)info->stacktop;
    ExceptionSpec spec;
    const char *p;
#pragma exception_magic
    try {
        CallUnexpected();
    } catch (...) {
        p = DecodeUnsignedNumber(unexp + 1, &spec.count);
        p = DecodeUnsignedNumber(p, &spec.flags);
        spec.types = DecodeSignedNumber(p, &spec.offset);
        if (IsInSpecification(((CatchInfo *)&__exception_magic)->typeinfo, &spec))
            throw;
        if (IsInSpecification(str_std_bad_exception, &spec)) {
            BadException e;
            e.vtable = UnexpectedHandler_data_020c8750;
            ThrowException(str_std_exception_std_bad_exception, &e, (void *)DoNothing_020b5ad4);
        }
    }
    CallTerminate();
}
