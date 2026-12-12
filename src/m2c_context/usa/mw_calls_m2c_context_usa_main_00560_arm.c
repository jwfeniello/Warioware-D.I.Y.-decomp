/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructListControl main_02011f90_usa_context
#define ConstructWidget_0200dc94 target_0200dc94
#define SetControlVisibility target_0200ea20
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


 ConstructWidget_0200dc94();
 SetControlVisibility();
extern M2C_UNK target_020c064c;

void * ConstructListControl(void *arg0) {
    ConstructWidget_0200dc94((s32 **) arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c064c;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0x30;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0x10;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s8 *, 0xD8) = 1;
    SetControlVisibility(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x21) = (u8) ((M2C_FIELD(arg0, u8 *, 0x21) & ~1) | 1);
    return arg0;
}

