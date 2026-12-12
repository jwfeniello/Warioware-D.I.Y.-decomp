/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionScrollWidget_021e9894 ov018_021e9894_usa_m2c_sweep_sp2p4_natural
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlOffsetX target_0200f520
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
 SetControlPositionAndRefresh();
 SetControlOffsetX();
extern M2C_UNK target_02208998;

void PositionScrollWidget_021e9894(void *arg0) {
    SetControlPositionAndRefresh(arg0 + 0x3E3C, M2C_FIELD(&target_02208998, s16 *, 0x42), M2C_FIELD(&target_02208998, s16 *, 0x44));
    SetControlOffsetX(arg0 + 0x3E3C, 0x20);
    M2C_FIELD(arg0, u8 *, 0x3E68) = (u8) (M2C_FIELD(arg0, u8 *, 0x3E68) & ~1);
}

