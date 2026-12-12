/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitChannelRequests main_0201ac1c_usa_m2c_sweep_sp2p4_byte_s
#define ClearChannelRequests main_0201acb0_usa_m2c_sweep_sp2p4_byte_s
#define AllocChannelBuffer target_0201abd4
#define ClearChannelRequest target_0201ac98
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
 AllocChannelBuffer();
 ClearChannelRequest();

void InitChannelRequests(void *arg0) {
    u32 var_r6;

    var_r6 = 0;
    do {
        AllocChannelBuffer(arg0, (void *) ((var_r6 * 0xC) + (((void *)arg0) + 0x1520)));
        var_r6 += 1;
    } while (var_r6 < 0x10U);
}

void ClearChannelRequests(void *arg0) {
    u32 var_r6;

    var_r6 = 0;
    do {
        ClearChannelRequest(arg0, (var_r6 * 0xC) + (((void *)arg0) + 0x1520));
        var_r6 += 1;
    } while (var_r6 < 0x10U);
}

