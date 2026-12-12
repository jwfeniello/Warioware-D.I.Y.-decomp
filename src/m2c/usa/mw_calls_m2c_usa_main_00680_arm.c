/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AssertChannelStateMatches main_02018744_usa_m2c
#define GetPendingByteCount main_02018be8_usa_m2c
#define HasFreeCapacityEncoded main_02018d94_usa_m2c
#define SetChannelStateActive main_020187e4_usa_m2c
#define GetEncodeChunkSize main_02018dc0_usa_m2c
#define SetChannelRequestParams main_0201896c_usa_m2c
#define SetChannelItemParams main_02018c48_usa_m2c
#define ChannelBaseDestructor_02018698 main_02018698_usa_m2c
#define ClampBlockSizeA main_020189dc_usa_m2c
#define HasFreeCapacityA main_020189b0_usa_m2c
#define ClampBlockSizeB main_02018d64_usa_m2c
#define DestroyChannelObject_0201864c main_0201864c_usa_m2c
#define ClampChannelLength main_02018934_usa_m2c
#define ChannelBaseDestructor_02018608 main_02018608_usa_m2c
#define GetDecodeChunkSize main_0201966c_usa_m2c
#define MemCopyWrapper main_0201856c_usa_m2c
#define SetRecordBlockField30 main_02018c00_usa_m2c
#define GetIndexedBlockAddress target_02018a0c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 OperatorDelete_02002878();
 target_0201856c();
extern M2C_UNK target_020c0a28;
s32 GetIndexedBlockAddress();
u32 target_020189dc();
u32 target_02018dc0();

void AssertChannelStateMatches(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r2;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r2 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r2 = 0;
    }
    if (arg1 == var_r2) {
        return;
    }
    target_0201856c(0x206);
}

s32 GetPendingByteCount(void *arg0) {
    u32 temp_r0;
    u32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, u32 *, 0xC);
    temp_r0 = M2C_FIELD(arg0, u32 *, 8);
    if (temp_r0 > temp_r1) {
        return temp_r0 - temp_r1;
    }
    return 0;
}

s32 HasFreeCapacityEncoded(void *arg0) {
    u32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u32 *, 8);
    if (target_02018dc0(arg0, GetIndexedBlockAddress()) < temp_r4) {
        return 1;
    }
    return 0;
}

void SetChannelStateActive(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) != 1) {
        target_0201856c(0x22C);
    }
    M2C_FIELD(arg0, s32 *, 4) = 2;
}

u32 GetEncodeChunkSize(void *arg0, s32 arg1) {
    u32 sp4;
    u32 sp0;
    u32 *var_r0;
    u32 temp_r0;
    u32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    sp0 = temp_r2;
    temp_r0 = arg1 * (M2C_FIELD(arg0, s32 *, 0x10) - 2);
    sp4 = temp_r0;
    if (temp_r2 < temp_r0) {
        var_r0 = &sp0;
    } else {
        var_r0 = &sp4;
    }
    return *var_r0;
}

void SetChannelRequestParams(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 var_r1;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0201856c(0x29C);
    }
    M2C_FIELD(arg0, s32 *, 0x44) = arg1;
    M2C_FIELD(arg0, s32 *, 0x48) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg2;
}

void SetChannelItemParams(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 var_r1;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0201856c(0x328);
    }
    M2C_FIELD(arg0, s32 *, 0x38) = arg1;
    M2C_FIELD(arg0, s32 *, 0x3C) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg2;
}

void * ChannelBaseDestructor_02018698(void *arg0) {
    s32 temp_r0;
    s32 var_r1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c0a28;
    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0201856c(0x1E5);
    }
    return arg0;
}

u32 ClampBlockSizeA(void *arg0, s32 arg1) {
    u32 sp4;
    u32 sp0;
    u32 *var_r0;
    u32 temp_r0;
    u32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    sp0 = temp_r2;
    temp_r0 = arg1 * M2C_FIELD(arg0, s32 *, 0x10);
    sp4 = temp_r0;
    if (temp_r2 < temp_r0) {
        var_r0 = &sp0;
    } else {
        var_r0 = &sp4;
    }
    return *var_r0;
}

s32 HasFreeCapacityA(void *arg0) {
    u32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u32 *, 8);
    if (target_020189dc(arg0, GetIndexedBlockAddress()) < temp_r4) {
        return 1;
    }
    return 0;
}

u32 ClampBlockSizeB(void *arg0, s32 arg1) {
    u32 sp4;
    u32 sp0;
    u32 *var_r0;
    u32 temp_r0;
    u32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    sp0 = temp_r2;
    temp_r0 = arg1 * M2C_FIELD(arg0, s32 *, 0x10);
    sp4 = temp_r0;
    if (temp_r2 < temp_r0) {
        var_r0 = &sp0;
    } else {
        var_r0 = &sp4;
    }
    return *var_r0;
}

void * DestroyChannelObject_0201864c(void *arg0) {
    s32 temp_r0;
    s32 var_r1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c0a28;
    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0201856c(0x1E5);
    }
    OperatorDelete_02002878(arg0);
    return arg0;
}

void ClampChannelLength(void *arg0, u32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x20) != 0) {
        target_0201856c(0x284);
    }
    if (arg1 < (u32) M2C_FIELD(arg0, u32 *, 0x14)) {
        M2C_FIELD(arg0, u32 *, 0x14) = arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
}

void * ChannelBaseDestructor_02018608(void *arg0) {
    s32 temp_r0;
    s32 var_r1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c0a28;
    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0201856c(0x1E5);
    }
    return arg0;
}

u32 GetDecodeChunkSize(void *arg0, s32 arg1) {
    u32 sp4;
    u32 sp0;
    u32 *var_r0;
    u32 temp_r0;
    u32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    sp0 = temp_r2;
    temp_r0 = arg1 * (M2C_FIELD(arg0, s32 *, 0x10) - 2);
    sp4 = temp_r0;
    if (temp_r2 < temp_r0) {
        var_r0 = &sp0;
    } else {
        var_r0 = &sp4;
    }
    return *var_r0;
}

void MemCopyWrapper(void) {
    target_0201856c();
}

void SetRecordBlockField30(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 4) == 2) {
        target_0201856c(0x2FD);
    }
    M2C_FIELD(arg0, s32 *, 0x30) = arg1;
}

