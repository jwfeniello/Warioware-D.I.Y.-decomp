/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShiftNetworkQueueEntries main_02023d04_usa_m2c_sweep_sp2p4_natural_s
#define MemClearWrapper target_02020b8c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 MemClearWrapper();

void ShiftNetworkQueueEntries(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r2;
    void *temp_r1;

    if (arg1 == 4) {
        MemClearWrapper(0x1299);
    }
    if (M2C_FIELD(arg0, s32 *, 0xF9C) == 0) {
        MemClearWrapper(0x129A);
    }
    var_r2 = 0;
    do {
        temp_r1 = arg0 + (var_r2 * 4);
        temp_r0 = M2C_FIELD(temp_r1, s32 *, 0xFA0);
        var_r2 += 1;
        M2C_FIELD(temp_r1, s32 *, 0xF9C) = temp_r0;
        M2C_FIELD(temp_r1, s32 *, 0xFAC) = (s32) M2C_FIELD(temp_r1, s32 *, 0xFB0);
    } while (var_r2 < 3);
    M2C_FIELD(arg0, s32 *, 0xFA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xFB8) = 0;
}

