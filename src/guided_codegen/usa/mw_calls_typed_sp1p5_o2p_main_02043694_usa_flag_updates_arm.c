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
extern M2C_UNK target_020b8118;
extern M2C_UNK target_020b8158;
extern M2C_UNK target_020b8198;
extern M2C_UNK target_020b81d8;
extern M2C_UNK target_020b8218;
extern M2C_UNK target_020b8258;
extern M2C_UNK target_020b82d8;
extern M2C_UNK target_020c210c;
extern M2C_UNK target_021a2d5f;
extern s32 target_020c2164;
extern s32 target_020c21b0;
extern s32 target_020c21bc;
extern s32 target_020c21d0;
extern s32 target_020c21e4;
extern s32 target_021a0a38;
s16 target_0200eeec(void *);
s32 target_0200aa84(void *);
s32 target_0200c4b8(s32, s32, s32, s32, s32);
s32 target_02012898(void *);
s8 * target_0200c084(void *, s8 *);
u32 target_02042fa0(u8 *, s32);
void * target_0200fe84(void);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02045c94(void *);
void target_01ff81c4(void *);
void target_01ff82f0(void *, s32, u32);
void target_01ff8364(void *);
void target_01ff87cc(void *, s32, s32);
void target_0200136c(M2C_UNK *);
void target_020087c8(s32, s32, s32, s32, u32 *);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02008dec(void *);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200c034(void *);
void target_0200c250(void *, s32, s32);
void target_0200d75c(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200d91c(void *, s32);
void target_0200da28(void *, s32, u32);
void target_0200e560(void *, s16, s16);
void target_0200ea20(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_0200f084(void *, s16, s32, u16, u8);
void target_020118bc(void *, s32, s32, s32);
void target_0203734c(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void target_0204436c(void *);
void target_02044bfc(void *);
void target_02044db0(void *);
void target_02045a08(void *, u8, u8);
void target_02045a5c(void *, u8, u32);
void target_02045c58(void *);
void target_0208b098(M2C_UNK *, s32, s32, s32, s32);
void target_020b5f70(void *, s32, s32, void *, void *);

void main_02043694_usa_flag_updates(void *arg0) {
    s32 var_r4;

    target_01ff8364(arg0);
    target_02008dec(arg0 + 0x28);
    target_0200136c(&target_020c21b0);
    if (M2C_FIELD(arg0, u8 *, 0xCD) == 0) {
        target_02009380(arg0 + 0x28, &target_020c21bc, 0, 0);
    } else {
        target_02009380(arg0 + 0x28, &target_020c21d0, 0, 0);
    }
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s8 *, 0xC5) = 0;
    var_r4 = 0x17;
    {M2C_FIELD(arg0, u8 *, 0xCC) &= ~1;M2C_FIELD(arg0, u8 *, 0xCC) = M2C_FIELD(arg0, u8 *, 0xCC) | 2;}
    if (M2C_FIELD(arg0, u8 *, 0xCD) != 0) {
        var_r4 = 0x1E;
    }
    target_01ff82f0(arg0, var_r4, 3U);
    target_020088e0(0x26, &target_020c21e4, 0, 0);
    target_0208b098(arg0 + 0x3C, M2C_FIELD(arg0, s32 *, 4), var_r4, 3, 4);
    target_0203734c(arg0 + 0x54, arg0 + 0x3C, &target_021a0a38, 0, 4);
    target_01ff87cc(arg0, 0x26, 0x200);
}
