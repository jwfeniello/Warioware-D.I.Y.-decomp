/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySaveRecordWithChecksum main_0202d9d4_usa_m2c_abi_sweep_sp2p4_byte
#define GenerateRecordCodeChars main_0202dba0_usa_m2c_abi_sweep_sp2p4_natural
#define FreeHeapLocked target_0200274c
#define MemCopyAsm target_020956d8
#define ByteChecksum target_0202d3e8
#define GetSaveRecordSize target_0202d410
#define AllocWithFlags target_02002730
#define _s32_div_f target_020b3f68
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK FreeHeapLocked();
M2C_UNK MemCopyAsm();
M2C_UNK _s32_div_f();
extern u64 target_020b3f68_pair();
s32 ByteChecksum();
s32 GetSaveRecordSize();
void * AllocWithFlags();

s32 CopySaveRecordWithChecksum(M2C_UNK *arg0, void *arg1) {
    s32 temp_r0;
    s32 var_r4;
    void *var_r5;

    temp_r0 = GetSaveRecordSize(M2C_FIELD(arg0, u8 *, 0xA4));
    var_r5 = arg1;
    if (arg1 == NULL) {
        var_r5 = AllocWithFlags(temp_r0, 0);
    }
    MemCopyAsm(arg0, var_r5, temp_r0);
    M2C_FIELD(var_r5, s32 *, 0x10) = 0;
    M2C_FIELD(var_r5, s32 *, 0x14) = 0;
    M2C_FIELD(var_r5, s32 *, 4) = 0;
    if (M2C_FIELD(arg0, s32 *, 0x14) == ByteChecksum(((void *)var_r5) + 0x100, temp_r0 - 0x100)) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (arg1 == NULL) {
        FreeHeapLocked(var_r5);
    }
    return var_r4;
}

void GenerateRecordCodeChars(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xCF) = 0x6F;
    M2C_FIELD(arg0, s8 *, 0xD0) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x37) + (M2C_FIELD(arg0, u8 *, 0x35) + M2C_FIELD(arg0, u8 *, 0x36)), 0x1A)) + 0x61);
    M2C_FIELD(arg0, s8 *, 0xD1) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x3A) + (M2C_FIELD(arg0, u8 *, 0x38) + M2C_FIELD(arg0, u8 *, 0x39)), 0x1A)) + 0x61);
    M2C_FIELD(arg0, s8 *, 0xD2) = (s8) (SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, u8 *, 0x3D) + (M2C_FIELD(arg0, u8 *, 0x3B) + M2C_FIELD(arg0, u8 *, 0x3C)), 0x1A)) + 0x61);
}

