/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __unexpected main_020b5a2c_usa_UnexpectedHandler
#define DecodeUnsignedNumber target_020b4a08
#define IsInSpecification target_020b59a8
#define std_unexpected target_020b6484
#define std_terminate target_020b646c
#define DecodeSignedNumber target_020b497c
#define ThrowException target_020b67e8
#define DestructBadException target_020b5ad4
#define gBadExceptionVtable target_020c8750
#define str_std_bad_exception target_020c875c
#define str_std_exception_std_bad_exception target_020c8774
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* A function's throw() list. */
struct Specification {
    u32 count;                     /* 0x00 */
    u32 handler;                   /* 0x04 */
    u32 catchInfo;                 /* 0x08 */
    u32 types;                     /* 0x0C addresses of the type names, not aligned */
};

struct BadException {
    void *vtable;
};

extern "C" {
void std_unexpected(void);
void std_terminate(void);
const char *DecodeUnsignedNumber(const char *data, u32 *number);
u32 DecodeSignedNumber(const char *data, u32 *number);
int IsInSpecification(void *type, Specification *specification);
void ThrowException(void *type, void *object, void *destructor);
void DestructBadException(void *exception);
extern u8 gBadExceptionVtable[];
extern u8 str_std_bad_exception[]; /* its name in a throw() list */
extern u8 str_std_exception_std_bad_exception[]; /* its name for throw */
}

/* Runs when a function throws something that is not in its throw() list: calls
 * the unexpected handler. That one may throw another exception, which goes on
 * if the list has it; else std::bad_exception does, if the list has that. In
 * all other cases the program ends. */
extern "C" void __unexpected(CatchInfo *caught) {
    const char *action = (const char *)caught->specification;
    Specification allowed;
    const char *data;
#pragma exception_magic
    try {
        std_unexpected();
    } catch (...) {
        data = DecodeUnsignedNumber(action + 1, &allowed.count);
        data = DecodeUnsignedNumber(data, &allowed.handler);
        allowed.types = DecodeSignedNumber(data, &allowed.catchInfo);
        if (IsInSpecification(((CatchInfo *)&__exception_magic)->type, &allowed)) {
            throw;
        }
        if (IsInSpecification(str_std_bad_exception, &allowed)) {
            BadException exception;
            exception.vtable = gBadExceptionVtable;
            ThrowException(str_std_exception_std_bad_exception, &exception, (void *)DestructBadException);
        }
    }
    std_terminate();
}
