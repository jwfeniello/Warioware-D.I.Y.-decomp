/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsInSpecification main_020b59a8_usa_IsInSpecification
#define ThrowCatchCompare target_020b64bc
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* A function's throw() list. */
struct Specification {
    unsigned count;                /* 0x00 */
    unsigned handler;              /* 0x04 */
    unsigned catchInfo;            /* 0x08 */
    u8 *types;                     /* 0x0C addresses of the type names, not aligned */
};
extern "C" int ThrowCatchCompare(void *thrown, void *wanted, int *offset);

/* Whether a function may throw this type. */
extern "C" int IsInSpecification(void *type, Specification *specification) {
    u8 *position = specification->types;

    for (unsigned i = 0; i < specification->count; i++, position += 4) {
        u32 allowed = UNALIGNED_WORD(position);
        volatile u32 stored = allowed; /* the code keeps it on the stack too */
        int offset;

        if (ThrowCatchCompare(type, (void *)allowed, &offset)) {
            return TRUE;
        }
    }
    return FALSE;
}
