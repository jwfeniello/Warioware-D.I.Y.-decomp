/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferChoiceWidgets ov005_02201a5c_usa_narrow_args
#define DynamicCast target_020b6384
#define IsTransferIdleFlagClear target_0220286c
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4_a3731669319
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


extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 IsTransferIdleFlagClear(void *);
void SetEntryAnimation(void *, s32, s32);
void target_02037bd4(void *, void *, u8, s32, s32);

void UpdateTransferChoiceWidgets(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    extern void ActivateButtonAndPlaySound(void *, void *, s32, s32, s32);
    s32 outgoing_0;
    void *var_r4;

    var_r4 = arg1;
    if (arg1 != NULL) {
        var_r4 = (void *) DynamicCast((s32 *) arg1, &target_020c0544, &target_020c0588, -1);
    }
    if ((arg2 != 0) && (M2C_FIELD(arg0, u8 *, 0x254F) == 0) && (arg3 != 0) && (IsTransferIdleFlagClear(arg0) != 0)) {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, arg2, 0, outgoing_0);
        return;
    }
    SetEntryAnimation(var_r4, arg2, 0);
}

