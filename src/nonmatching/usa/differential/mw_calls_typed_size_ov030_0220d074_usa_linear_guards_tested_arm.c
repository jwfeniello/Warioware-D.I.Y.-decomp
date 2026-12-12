/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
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


extern void Copy32(u32, u32, u32);

typedef struct Entry {
    u8 a;
    u8 b;
    u8 level;
    u8 kind : 7;
    u8 flag : 1;
} Entry;

typedef struct Obj {
    u8 pad[0x444];
    Entry entries[11];
    u8 data[16][0xc0];
} Obj;

#pragma always_inline on
static inline u8 GetLevel(u16 v) {
    return ((v & 2) == 0) ? (u8)((v >> 2) + 0x19) : (u8)(v >> 2);
}

void ov030_0220d074_usa_linear_guards(s32 arg0, void * arg1, u8 arg2, Obj * arg3) {
    u16 value0 = *(u16 *)((u8 *)arg1 + 2);
    Entry *e = &arg3->entries[arg0];
    u8 *dst = arg3->data[0];
    u32 off = arg0 * 0xc0;
    u8 level = GetLevel(value0);
    if (level > e->level) {
        e->level = level;
        e->kind = arg2;
    }
    Copy32((u32)arg1, (u32)(dst + off), 0xc0);
}
