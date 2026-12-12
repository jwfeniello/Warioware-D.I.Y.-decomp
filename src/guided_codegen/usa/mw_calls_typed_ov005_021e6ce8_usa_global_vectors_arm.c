/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptIfEnabled ov005_021e6ce8_usa_global_vectors
#define SetTransferPanelCallback target_021fbcd8_a2485581291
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

struct Data_func_ov005_021e6ce8_arg0 {
    u8 padding_0[9640];
    u8 field_25a8;
    u8 field_25a9;
};
struct Data_func_ov005_021fbcd8_arg0 {
    u8 padding_0[9540];
    u32 field_2544;
    u32 field_2548;
    u8 field_254c;
};
extern M2C_UNK target_02205f70;
void target_021fbcd8(struct Data_func_ov005_021fbcd8_arg0 *, s8, s32, s32);


typedef struct { s32 x, y; } CoordinatePair;

void StartTransferPromptIfEnabled(struct Data_func_ov005_021e6ce8_arg0 *arg0) {
    extern void SetTransferPanelCallback();
    if (arg0->field_25a8 == 0) {
        return;
    }
    arg0->field_25a9 = 1;
    struct Data_func_ov005_021fbcd8_arg0 * call_value_6_0 = (struct Data_func_ov005_021fbcd8_arg0 *)((struct Data_func_ov005_021fbcd8_arg0 *) arg0);
    SetTransferPanelCallback(call_value_6_0, M2C_FIELD(&target_02205f70, const CoordinatePair *, 0), 1);
    arg0->field_25a8 = 1;
}
