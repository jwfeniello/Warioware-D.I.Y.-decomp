/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelModeAndConfigure main_02019fe8_usa_m2c
#define SetChannelSlotEntry target_0201ae58
#define ClearChannelRequests target_0201acb0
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


 ClearChannelRequests();
 SetChannelSlotEntry();

void SetChannelModeAndConfigure(void *arg0, u8 arg1) {
    ClearChannelRequests();
    M2C_FIELD(arg0, u8 *, 4) = arg1;
    SetChannelSlotEntry(arg0, M2C_FIELD(arg0, u8 *, 4), 1, 0xFEFF, 0);
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        return;
    }
    SetChannelSlotEntry(arg0, 0U, 1, 0, 0);
}

