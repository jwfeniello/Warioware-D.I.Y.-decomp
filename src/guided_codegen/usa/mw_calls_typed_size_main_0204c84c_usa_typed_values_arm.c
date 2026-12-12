/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResolveScriptVariableOperandS16 main_0204c84c_usa_typed_values
#define GetScriptVariableSlot target_02048db8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021cc990;
s16 target_0204c84c(void **, s16 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);

struct TaggedValue { u32 kind; union { s32 word; s16 half; s8 signedByte; u8 unsignedByte; } data; };

s16 ResolveScriptVariableOperandS16(void **context, s16 *destination, const struct TaggedValue *value) {
    s8 index;
    u32 kind;

    if (value == NULL) {
        return *destination;
    }
    kind = value->kind;
    switch (kind) {
    default:
        break;
    case 0:
        *destination = (s16) value->data.word;
        break;
    case 1:
        *destination = (s16) value->data.word;
        break;
    case 2:
        *destination = (s16) value->data.half;
        break;
    case 3:
        *destination = (s16) value->data.signedByte;
        break;
    case 4:
        *destination = (s16) value->data.unsignedByte;
        break;
    case 6:
        index = (s8) value->data.signedByte;
        if (((s32) index >= 0) && ((s32) index < 8)) {
            target_0204c84c(context, destination, GetScriptVariableSlot(&target_021cc990, (u8) index));
        }
        break;
    }
    return *destination;
}
