/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplayFade main_02011f90_usa_context
#define ConstructDisplayObject target_0200dc94
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ConstructDisplayObject();
 SetControlVisibility();
extern M2C_UNK target_020c064c;

void * ConstructDisplayFade(void *arg0) {
    ConstructDisplayObject((s32 **) arg0);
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

