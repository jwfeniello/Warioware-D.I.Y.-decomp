/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutCreationModePanels ov012_021e9324_usa_pair_copies
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define AnimateCreationModePanels target_021e2da4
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov012_021e2da4_arg0_field18d3c {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov012_021e2da4_arg0_field1a964 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov012_021e2da4_arg0 {
    u8 padding_0[99140];
    u32 field_18344;
    u8 padding_18348[88];
    u32 field_183a0;
    u32 field_183a4;
    u8 padding_183a8[2452];
    struct Data_func_ov012_021e2da4_arg0_field18d3c * field_18d3c;
    u8 padding_18d40[4];
    u32 field_18d44;
    u8 padding_18d48[7196];
    struct Data_func_ov012_021e2da4_arg0_field1a964 * field_1a964;
    u8 padding_1a968[4];
    u32 field_1a96c;
    u8 padding_1a970[16052];
    u32 field_1e824;
};
struct Data_func_ov012_021e9324_arg0 {
    u8 padding_0[10602];
    s16 field_296a;
    u8 padding_296c[88540];
    u32 field_18348;
    u32 field_1834c;
    u8 padding_18350[80];
    u32 field_183a0;
    u32 field_183a4;
    u8 padding_183a8[25724];
    u32 field_1e824;
};
extern M2C_UNK target_020bfc00;
extern s32 target_021a2bd4;
typedef struct { u32 first, second; } RecoveredPair;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveControlToControl(void *, void *);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);
void AnimateCreationModePanels(struct Data_func_ov012_021e2da4_arg0 *);

void LayoutCreationModePanels(struct Data_func_ov012_021e9324_arg0 *arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r4;

    if (arg1 != 0) {
        MoveControlToControl(&arg0->padding_0[0x17C] + 0x18000, (void *) ((target_021a2bd4 * 0x170) + (s32) (&arg0->padding_0[0x29C] + 0x17C00)));
    } else {
        MoveSpriteToObjectPos(&arg0->padding_0[0x17C] + 0x18000, (void *) ((target_021a2bd4 * 0x170) + (s32) (&arg0->padding_0[0x29C] + 0x17C00)), 8U, 4);
    }
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0x17C] + 0x18000), target_021a2bd4, 0);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0xC] + 0x18000), 0, (s32) arg0->field_1e824);
    if ((arg0->field_296a == 3) && (target_021a2bd4 == 1)) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (var_r4 != 0) {
        if (arg0->field_1e824 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x64] + 0x18C00), var_r1);
        if (arg0->field_1e824 == 1) {
            var_r1_2 = 1;
        } else {
            var_r1_2 = 0;
        }
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x8C] + 0x1A800), var_r1_2);
        if (var_r4 == 0) {
            return;
        }
        AnimateCreationModePanels((struct Data_func_ov012_021e2da4_arg0 *) arg0);
        return;
    }
    *(RecoveredPair *)&arg0->field_183a0 = *(const RecoveredPair *)&target_020bfc00;
    *(RecoveredPair *)&arg0->field_18348 = *(const RecoveredPair *)&target_020bfc00;
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x64] + 0x18C00), 0);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x8C] + 0x1A800), 0);
}

