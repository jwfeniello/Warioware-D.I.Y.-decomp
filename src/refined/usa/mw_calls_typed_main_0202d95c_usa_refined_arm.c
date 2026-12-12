/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCreationHeaderChecksumValid main_0202d95c_usa_refined
#define ByteChecksum target_0202d3e8
#define FreeHeapLocked target_0200274c
#define MemCopyAsm target_020956d8
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/save.h"

typedef int s32;
#define NULL 0
#define FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 FreeHeapLocked();
s32 MemCopyAsm();       /* (source, destination, size) */
s32 ByteChecksum();     /* (data, size) */
void *AllocWithFlags();

/* Checks the header checksum of a creation: copies the 0x100-byte header to
 * `scratch` (or a temporary heap block), zeroes the fields the checksum
 * leaves out (packedSize and both checksums) and compares ByteChecksum of
 * the copy with headerChecksum. Returns 1 when they match. */
s32 IsCreationHeaderChecksumValid(CreationHeader *creation, void *scratch) {
    s32 valid;
    volatile void *copy;  /* volatile: a plain pointer compiles differently */

    copy = scratch;
    if (copy == NULL) {
        copy = AllocWithFlags(SAVE_HEADER_SIZE, 0);
    }
    MemCopyAsm(creation, copy, SAVE_HEADER_SIZE);
    FIELD(copy, s32 *, OFFSET_OF(CreationHeader, headerChecksum)) = 0;
    FIELD(copy, s32 *, OFFSET_OF(CreationHeader, bodyChecksum)) = 0;
    FIELD(copy, s32 *, OFFSET_OF(CreationHeader, packedSize)) = 0;
    if (creation->headerChecksum == ByteChecksum(copy, SAVE_HEADER_SIZE)) {
        valid = 1;
    } else {
        valid = 0;
    }
    if (scratch == NULL) {
        FreeHeapLocked(copy);
    }
    return valid;
}
