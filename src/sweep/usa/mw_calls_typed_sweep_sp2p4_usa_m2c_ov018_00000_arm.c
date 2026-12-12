/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSubPanel ov018_021dfc1c_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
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
 SetControlVisibility();
 SetEntryAnimation();

void ShowSoundSubPanel(void *arg0) {
    u8 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u8 *, 0x20);
    if (M2C_FIELD(arg0, s32 *, 0x8270) != 4) {
        M2C_FIELD(arg0, u8 *, 0x20) = (u8) (temp_r2 & ~0x80);
        SetEntryAnimation((s32) (((void *)arg0) + 0x3818), 0, 0);
        SetControlVisibility((s32) (((void *)arg0) + 0x3988), 1);
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x20) = (u8) (temp_r2 & ~0x80);
    SetEntryAnimation((s32) (((void *)arg0) + 0x7C80), 0, 0);
    SetControlVisibility((s32) (((void *)arg0) + 0x7DF0), 1);
}

