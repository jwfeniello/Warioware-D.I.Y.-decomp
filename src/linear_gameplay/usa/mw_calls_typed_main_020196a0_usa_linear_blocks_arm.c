/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyChannelRecord main_020196a0_usa_linear_blocks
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

typedef struct { u32 words[3]; } GameWords3;


void * CopyChannelRecord(void * arg0, void * arg1) {
    u8 value0 = *(u8 *)(((u32)arg1));
    *(u8 *)(((u32)arg0)) = value0;
    GameWords3 value1 = *(GameWords3 *)((((u32)arg1) + 0x4));
    *(GameWords3 *)((((u32)arg0) + 0x4)) = value1;
    u8 value2 = *(u8 *)((((u32)arg1) + 0x10));
    *(u8 *)((((u32)arg0) + 0x10)) = value2;
    u16 value3 = *(u16 *)((((u32)arg1) + 0x12));
    *(u16 *)((((u32)arg0) + 0x12)) = value3;
    u16 value4 = *(u16 *)((((u32)arg1) + 0x14));
    *(u16 *)((((u32)arg0) + 0x14)) = value4;
    return (void *)(((u32)arg0));
}

