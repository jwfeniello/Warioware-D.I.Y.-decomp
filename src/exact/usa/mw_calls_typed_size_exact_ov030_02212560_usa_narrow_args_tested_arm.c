/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearQuad_02093bcc target_02093bcc
#define MemFill32_0209561c target_0209561c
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

struct Data_ClearQuad_02093bcc_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
extern M2C_UNK target_0224f73c;
extern M2C_UNK target_0224f750;
extern M2C_UNK target_02252768;
void ClearQuad_02093bcc(struct Data_ClearQuad_02093bcc_arg0 *);
void MemFill32_0209561c(u32, s32, u32);
void target_022127f8(void);

typedef struct { u32 a, b, c; } Trip;
typedef struct {
    u8 *buf;
    s32 field_4;
    u32 pad[3];
    s32 field_14;
} Ctx;
#define G (*(Ctx *)&target_02252768)

s32 ov030_02212560_usa_narrow_args(Trip *arg0) {
    void *(*alloc)(void *, s32);
    void *p;

    alloc = (void *(*)(void *, s32))arg0->a;
    if (G.buf != 0) {
        return 4;
    }
    p = alloc(&target_0224f73c, 0x11F4);
    G.buf = (u8 *)p;
    if (p == 0) {
        return 4;
    }
    MemFill32_0209561c((u32)p, 0, 0x11F4U);
    *(s32 *)(G.buf + 0x1004) = 0xFFFE7961;
    *(Trip *)(G.buf + 0x1108) = *arg0;
    if (G.field_14 != 0) {
        return 4;
    }
    p = alloc(&target_0224f750, 0x1C14);
    G.field_14 = (s32)p;
    if (p == 0) {
        return 4;
    }
    G.field_4 = 0;
    ClearQuad_02093bcc((struct Data_ClearQuad_02093bcc_arg0 *)(G.buf + 0x11DC));
    target_022127f8();
    return 0;
}
