/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateRecordChecksum main_0202d95c_usa_refined
#define FreeHeapLocked target_0200274c
#define MemCopyAsm target_020956d8
#define ByteChecksum target_0202d3e8
#define AllocWithFlags target_02002730
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK MemCopyAsm();
s32 ByteChecksum();
void * AllocWithFlags();

s32 ValidateRecordChecksum(M2C_UNK *arg0, void *arg1) {
    s32 var_r5;
    volatile void *var_r4;

    var_r4 = arg1;
    if (var_r4 == NULL) {
        var_r4 = AllocWithFlags(0x100, 0);
    }
    MemCopyAsm(arg0, var_r4, 0x100);
    M2C_FIELD(var_r4, s32 *, 0x10) = 0;
    M2C_FIELD(var_r4, s32 *, 0x14) = 0;
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if (M2C_FIELD(arg0, s32 *, 0x10) == ByteChecksum(var_r4, 0x100)) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    if (arg1 == NULL) {
        FreeHeapLocked(var_r4);
    }
    return var_r5;
}

