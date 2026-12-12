/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceMicrogameObjectAndUpdate itcm_01ffd884_usa_parameter_types
#define UpdateAttachedObjectPositions target_01ffd420
#define PlaceMicrogameObjectInRegion target_01ffd5a8
#define DrawMicrogameObjectFrame target_01ffdbdc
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


void UpdateAttachedObjectPositions(void **, u8 *, M2C_UNK *);
void PlaceMicrogameObjectInRegion(u32 *, s32, s32, s32, s32, s32, u8, s32);
void DrawMicrogameObjectFrame(void **, s32);

void PlaceMicrogameObjectAndUpdate(void **arg0, s32 arg1, void **arg2, s32 arg3, int arg4, s32 arg5, u8 arg6) {
    s32 outgoing_c;
    u8 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    s32 var_r4;

    outgoing_0 = (s32) arg4;
    outgoing_4 = arg5;
    outgoing_8 = (s32) arg6;
    outgoing_c = 8;
    PlaceMicrogameObjectInRegion((u32 *) arg0, arg1, (s32) arg2, arg3, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
    UpdateAttachedObjectPositions(arg0, (u8 *) arg1, NULL);
    var_r4 = 0;
    do {
        if (var_r4 != arg1) {
            DrawMicrogameObjectFrame(arg0, var_r4);
        }
        var_r4 += 1;
    } while (var_r4 < 0xF);
}

