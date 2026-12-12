/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferChannelIdle ov005_021ff5a0_usa_m2c
#define GetTransferModeIndex ov005_021ff568_usa_m2c
#define GetTransferChannelMode target_0201dc78
#define CountActiveChannels target_0201e204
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


extern void *target_021a2b34;
s32 GetTransferChannelMode();
u32 CountActiveChannels();

s32 IsTransferChannelIdle(void) {
    void *temp_r4;

    temp_r4 = target_021a2b34;
    if ((GetTransferChannelMode(temp_r4) == 4) || (CountActiveChannels(temp_r4) < 2U)) {
        return 1;
    }
    return 0;
}

s32 GetTransferModeIndex(void *arg0) {
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x25E4);
    var_r0 = 0;
    switch (temp_r1) {
    case 2:
        var_r0 = 3;
        
    default:
        return var_r0;
    case 0:
        return 1;
    case 1:
        return 2;
    }
}

