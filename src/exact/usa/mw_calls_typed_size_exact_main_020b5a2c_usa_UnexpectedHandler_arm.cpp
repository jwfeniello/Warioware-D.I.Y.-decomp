typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void target_020b6484(void);   /* unexpected */
void target_020b646c(void);   /* terminate */
const char *target_020b4a08(const char *p, u32 *out);
u32 target_020b497c(const char *p, u32 *out);
int target_020b59a8(void *typeinfo, void *spec);
void target_020b67e8(void *throwtype, void *object, void *dtor);
void target_020b5ad4(void *);
extern u8 target_020c8750[]; /* bad_exception vtable */
extern u8 target_020c875c[]; /* bad_exception catch type */
extern u8 target_020c8774[]; /* bad_exception throw type */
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
extern "C" void main_020b5a2c_usa_UnexpectedHandler(CatchInfo *info) {
    const char *unexp = (const char *)info->stacktop;
    ExceptionSpec spec;
    const char *p;
#pragma exception_magic
    try {
        target_020b6484();
    } catch (...) {
        p = target_020b4a08(unexp + 1, &spec.count);
        p = target_020b4a08(p, &spec.flags);
        spec.types = target_020b497c(p, &spec.offset);
        if (target_020b59a8(((CatchInfo *)&__exception_magic)->typeinfo, &spec))
            throw;
        if (target_020b59a8(target_020c875c, &spec)) {
            BadException e;
            e.vtable = target_020c8750;
            target_020b67e8(target_020c8774, &e, (void *)target_020b5ad4);
        }
    }
    target_020b646c();
}
