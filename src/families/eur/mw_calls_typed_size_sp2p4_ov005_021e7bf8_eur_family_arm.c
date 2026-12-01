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
extern M2C_UNK target_02206320_a1006;
s32 target_02201298_a1004(void);
s32 target_021fffd8(void);
s32 target_02201464(void *);
void * target_02203c6c_a1005(void *, void **, s32 *);
void target_0202e3fc_a1000(void *);
void target_0202e434_a1001(void *);
void target_022008c4_a1002(void *, s32, void *, s32);
void target_02200978_a1003(void *, s32, void *, s32);



void ov005_021e7bf8_eur_family(void *arg0) {
    s32 sp0;
    void *temp_r0;
    void *temp_r6;

    if ((target_02201298_a1004() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x299fc), s32 *, 0x10) == 3)) {
        sp0 = 0;
        temp_r6 = target_02203c6c_a1005(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &sp0);
        temp_r0 = target_02203c6c_a1005(arg0, M2C_FIELD(arg0, void ***, 0x25B8), NULL);
        target_0202e3fc_a1000(temp_r0);
        target_0202e434_a1001(temp_r0);
        target_022008c4_a1002(arg0, 0, temp_r6, sp0);
        M2C_FIELD(arg0, s32 *, 0x2614) = sp0;
        target_02200978_a1003(arg0, 0, arg0 + 0x25C4, 4);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0xac0);
    }
}
