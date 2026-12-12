/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTextBuffer main_02046980_usa_m2c_sweep_dsi12_volatile_s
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
extern M2C_UNK target_020c94f4;

void ProcessTextBuffer(void *arg0) {
    u8 var_r1;
    u8 var_r2;
    u8 var_r2_2;

    if (((u32) (VOL_FIELD(arg0, u8 *, 0xC8) << 0x1F) >> 0x1F) != 0) {
        VOL_FIELD(arg0, s32 *, 0x3D8) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x118);
        VOL_FIELD(arg0, s32 *, 0x3DC) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x11C);
        VOL_FIELD(arg0, s32 *, 0x3E0) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x120);
        VOL_FIELD(arg0, s32 *, 0x3E4) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x12C);
        VOL_FIELD(arg0, s32 *, 0x3E8) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x114);
        if (((u32) (VOL_FIELD(arg0, u8 *, 0xC8) << 0x1E) >> 0x1F) != 0) {
            var_r2 = VOL_FIELD(&target_020c94f4, u8 *, 0xF8);
        } else {
            var_r2 = VOL_FIELD(&target_020c94f4, u8 *, 0x100);
        }
        VOL_FIELD(arg0, u8 *, 0x3EC) = var_r2;
        var_r1 = VOL_FIELD(&target_020c94f4, u8 *, 0x110);
    } else {
        VOL_FIELD(arg0, s32 *, 0x3D8) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x240);
        VOL_FIELD(arg0, s32 *, 0x3DC) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x244);
        VOL_FIELD(arg0, s32 *, 0x3E0) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x248);
        VOL_FIELD(arg0, s32 *, 0x3E4) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x254);
        VOL_FIELD(arg0, s32 *, 0x3E8) = (s32) VOL_FIELD(&target_020c94f4, s32 *, 0x23C);
        if (((u32) (VOL_FIELD(arg0, u8 *, 0xC8) << 0x1E) >> 0x1F) != 0) {
            var_r2_2 = VOL_FIELD(&target_020c94f4, u8 *, 0x220);
        } else {
            var_r2_2 = VOL_FIELD(&target_020c94f4, u8 *, 0x228);
        }
        VOL_FIELD(arg0, u8 *, 0x3EC) = var_r2_2;
        var_r1 = VOL_FIELD(&target_020c94f4, u8 *, 0x238);
    }
    VOL_FIELD(arg0, u8 *, 0x3ED) = var_r1;
}

