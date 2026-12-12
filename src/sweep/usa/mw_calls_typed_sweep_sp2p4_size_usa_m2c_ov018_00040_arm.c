/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawScoreGridAndHideNotes ov018_021e6fd4_usa_m2c_sweep_sp2p4_natural_s
#define CopyTilemapRectangle target_0200906c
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
 CopyTilemapRectangle();
extern M2C_UNK target_021a0ae4;
extern s32 target_021a2c48;

void RedrawScoreGridAndHideNotes(s32 arg0) {
    s32 temp_r3;
    s32 var_ip;
    u8 temp_r1;
    void *var_r1;

    if (target_021a2c48 != 4) {
        var_r1 = arg0 + 0x259C;
    } else {
        var_r1 = arg0 + 0x25B0;
    }
    CopyTilemapRectangle(&target_021a0ae4, 2, 1, 0x1C, 0x13, var_r1, 0, 0);
    var_ip = 0;
    do {
        temp_r3 = (var_ip * 0x170) + (arg0 + 0xB08C);
        temp_r1 = M2C_FIELD(temp_r3, u8 *, 0x40);
        var_ip += 1;
        M2C_FIELD(temp_r3, s8 *, 0x40) = (s8) (temp_r1 & ~1);
    } while (var_ip < 0x7F);
}

