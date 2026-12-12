/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueCanvasToVramDmaCopy itcm_01ff87fc_usa_m2c
#define QueueDmaCopy target_02002918
#define GetGraphicsTileBase target_02008ac0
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


 QueueDmaCopy();
extern M2C_UNK target_020c88a4;
s32 GetGraphicsTileBase();

void QueueCanvasToVramDmaCopy(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r4 != 0) {
        if (arg1 & 0x10) {
            QueueDmaCopy(&target_020c88a4, arg2 + temp_r4, arg3 + GetGraphicsTileBase(arg1 & ~0x20), arg4, 0x20, 0);
        }
        if (arg1 & 0x20) {
            QueueDmaCopy(&target_020c88a4, arg2 + temp_r4, arg3 + GetGraphicsTileBase(arg1 & ~0x10), arg4, 0x20, 0);
        }
    }
}

