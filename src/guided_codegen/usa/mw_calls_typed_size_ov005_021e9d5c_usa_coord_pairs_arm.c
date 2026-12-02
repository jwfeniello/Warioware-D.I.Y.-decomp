/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022050f8;
extern M2C_UNK target_02205490;
extern M2C_UNK target_02205b90;
extern M2C_UNK target_02205c00;
extern M2C_UNK target_02205c08;
extern s32 target_021a2760;
extern void *target_021a2b90;
s32 target_021ea9f4(void *);
s8 * target_0200c3cc(M2C_UNK *, s32);
void * target_021fc8ec(void *, u32);
void target_02005ba4(void *, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_020386ec(void *, void *, s32, s32);
void target_020387d4(void);
void target_0209561c(u32, s32, u32);
void target_021dee44(void *);
void target_021e9df4(void *);
void target_021e9e20(void *);
void target_021ea128(void *);
void target_021ea6ac(void *, void *);
void target_021f0938(s32);
void target_021f0a5c(s32);
void target_021f0c44(void *);
void target_021fa5b0(void *, s32);
void target_021fae40(void *, s32, s8, s8);
void target_021fbcd8(void *, s8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void target_021fc26c(void *, s32, s32);
void target_021fc350(void *, s32, s32);
void target_021fcb2c(void *, s8 *, void *, void *);
void target_021fcbf4(void *, u8, s8, s32, s32);
void target_021ff694(void *, s32, void *, s32);

void ov005_021e9d5c_usa_coord_pairs(void *arg0) {
    extern void target_020386ec_a296093163(void *, void *, Copy2);
    extern void target_021fc26c_a3935904891(void *, Copy2);
    Copy2 local_0_2;



    target_021fc26c_a3935904891(arg0, M2C_FIELD(&target_022050f8, const Copy2 *, 0x0));
    target_021fcb2c(arg0, target_0200c3cc(&target_021a2760, 0x70098), NULL, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xC78);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    target_020386ec_a296093163(arg0, NULL, local_0_2);
    target_021e9df4(M2C_FIELD(arg0, void **, 0x28E7C));
    target_021e9e20(M2C_FIELD(arg0, void **, 0x28E7C));
}
