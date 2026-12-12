/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSelectedEntryMessage ov016_021e3aa0_usa_m2c_records_flowtables_sweep_sp2p4_loop1
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define MoveSpriteToObjectPos target_0200f144
#define DrawWrappedMessage target_021e3bec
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov016_021e3aa0_arg0 {
    u8 padding_0[50904];
    u32 field_c6d8;
};
struct Data_func_ov016_021e3bec_arg0 {
    u8 padding_0[9492];
    u32 field_2514;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021e41ec;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021e6108;
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(struct Data_SeekControlAnimationToEnd_arg0 *);
void LoadTwoResources(M2C_UNK *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void DrawWrappedMessage(struct Data_func_ov016_021e3bec_arg0 *, s8 *);

void DrawSelectedEntryMessage(struct Data_func_ov016_021e3aa0_arg0 *arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r2;
    s32 var_r4;

    LoadTwoResources(&target_021e6108);
    arg0->field_c6d8 = (u32) arg1;
    if ((arg1 >= 0) && (arg1 < 2)) {
        LoadScreenTilemap(&target_021a0ad0, *(u32 *)((u8 *)&target_021e41ec + (((arg1 + 9) * 4))), 0, 0);
        if (((u32) (arg0->padding_0[0x54C8] << 0x1C) >> 0x1F) != 0) {
            var_r4 = 1;
        } else {
            var_r4 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xA8] + 0x5400), 1);
        MoveSpriteToObjectPos(&arg0->padding_0[0xA8] + 0x5400, (void *) ((arg0->field_c6d8 * 0x170) + (s32) (&arg0->padding_0[0x1C8] + 0x5000)), 8U, 4);
        if (var_r4 == 0) {
            SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_0[0xA8] + 0x5400));
        }
        if (arg0->field_c6d8 == 1) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x348] + 0x6000), var_r1);
        if (arg0->field_c6d8 == 0) {
            var_r2 = 0x1C0006;
        } else if (target_021a2c24 == 3) {
            var_r2 = 0x1C0003;
        } else {
            var_r2 = 0x1C0000;
        }
        DrawWrappedMessage((struct Data_func_ov016_021e3bec_arg0 *) arg0, GetMessageString(&target_021a2760, var_r2 + target_021a2c90));
        return;
    }
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) &arg0->padding_0[0x3280], 0);
}

