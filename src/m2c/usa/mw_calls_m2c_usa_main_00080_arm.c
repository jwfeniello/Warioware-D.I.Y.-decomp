/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocFromHeapAndClear main_020027f8_usa_m2c
#define Alloc main_02002840_usa_m2c
#define OperatorDelete_02002884 main_02002884_usa_m2c
#define AllocArray main_0200285c_usa_m2c
#define AllocWithFlags main_02002730_usa_m2c
#define OperatorDelete_02002878 main_02002878_usa_m2c
#define CallWithInterruptsDisabled_020026b8 target_020026b8
#define FreeHeapLocked target_0200274c
#define MemFill32_0209561c target_0209561c
#define NNS_FndAllocFromExpHeapEx target_02087ec8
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


 CallWithInterruptsDisabled_020026b8();
 FreeHeapLocked();
 MemFill32_0209561c();
s32 NNS_FndAllocFromExpHeapEx();

s32 AllocFromHeapAndClear(s32 *arg0, u32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK var_r2;
    s32 temp_r0;

    if (arg2 != 0) {
        var_r2 = -0x20;
    } else {
        var_r2 = 0x20;
    }
    temp_r0 = NNS_FndAllocFromExpHeapEx(*arg0, arg1, var_r2);
    if ((temp_r0 != 0) && (arg3 != 0)) {
        MemFill32_0209561c(temp_r0, 0, arg1);
    }
    return temp_r0;
}

void Alloc(u32 arg0) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    CallWithInterruptsDisabled_020026b8(arg0, var_r1, 0);
}

void OperatorDelete_02002884(void) {
    FreeHeapLocked();
}

void AllocArray(u32 arg0) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    CallWithInterruptsDisabled_020026b8(arg0, var_r1, 0);
}

void AllocWithFlags(u32 arg0, s32 arg1) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    CallWithInterruptsDisabled_020026b8(arg0, var_r1, arg1);
}

void OperatorDelete_02002878(void) {
    FreeHeapLocked();
}

