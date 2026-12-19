/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCreationBodyChecksumValid main_0202d9d4_usa_m2c_abi_sweep_sp2p4_byte
#define MakeBrandCode main_0202dba0_usa_m2c_abi_sweep_sp2p4_natural
#define FreeHeapLocked target_0200274c
#define MI_CpuCopy8 target_020956d8
#define ByteChecksum target_0202d3e8
#define GetCreationSize target_0202d410
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/save.h"
typedef unsigned long long u64;

void FreeHeapLocked();
void MI_CpuCopy8();
extern u64 target_020b3f68_pair();         /* _s32_div_f: the quotient, and the remainder in the second register */
int ByteChecksum();
int GetCreationSize();
void *AllocWithFlags();

#define REMAINDER(value) ((unsigned)((u64)(value) >> 32))
#define LETTERS 26
/* A letter a-z made from three characters of the brand name. */
#define BRAND_LETTER(b, i) \
    (REMAINDER(target_020b3f68_pair((b)[(i) + 2] + ((b)[i] + (b)[(i) + 1]), LETTERS)) + 'a')

/* Whether the body of a creation matches its checksum. `work` is a buffer of
 * the creation's size for the copy the check needs, or null to allocate
 * one. */
int IsCreationBodyChecksumValid(CreationHeader *creation, CreationHeader *work) {
    int size;
    int valid;
    CreationHeader *copy;

    size = GetCreationSize(creation->kind);
    copy = work;
    if (work == 0) {
        copy = AllocWithFlags(size, 0);
    }
    MI_CpuCopy8(creation, copy, size);
    copy->headerChecksum = 0;
    copy->bodyChecksum = 0;
    copy->packedSize = 0;
    if (creation->bodyChecksum == ByteChecksum(copy + 1, size - SAVE_HEADER_SIZE)) {
        valid = 1;
    } else {
        valid = 0;
    }
    if (work == 0) {
        FreeHeapLocked(copy);
    }
    return valid;
}

/* Makes the four-letter code of the package number (CreationHeader.code)
 * from the first nine characters of the brand: "o" and three letters. The
 * ship screen replaces it when the brand has a code of its own. */
void MakeBrandCode(CreationHeader *creation) {
    creation->code[0] = 'o';
    creation->code[1] = BRAND_LETTER(creation->brand, 0);
    creation->code[2] = BRAND_LETTER(creation->brand, 3);
    creation->code[3] = BRAND_LETTER(creation->brand, 6);
}
