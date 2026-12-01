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
M2C_UNK ** target_02012908(M2C_UNK **);
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021ea1a8;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ed184;
extern M2C_UNK target_021ed6e0;
extern M2C_UNK target_021ed740;
extern M2C_UNK target_021ed7b0;
extern s32 *target_021cb850;
extern s32 target_021a2760;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
s32 target_02005b70(void *);
s32 target_02012898(void *);
s32 target_020129c0(void *);
s32 target_02030964(s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_0200ef44_a4(void *, s16, s16, s32);
void  target_0200f084_a7(void *, s16, s32, u16, u8, s32, s32);
void  target_0200f274_a3(void *, u16, s32);
void * target_01ff81fc(void *);
void * target_02005b54(void *);
void * target_02008c44(void *);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02011b58(void *);
void * target_02011bc0(void *);
void * target_02011f90(void *);
void * target_020346c0(void *);
void * target_02035084(void *, void *);
void * target_02039e10(void *);
void * target_0203a888(void *);
void * target_02045d24(void *);
void * target_02046ad8(void *);
void target_01ff81c4(void *);
void target_01ff8364(void *);
void target_0200138c(void *);
void target_0200274c(void);
void target_02008c18(void *);
void target_02008dec(void *);
void target_02008fac(void *, s32, void *);
void target_02008fe0(void *, s32, s32, void *);
void target_0200aa2c(void *, s16);
void target_0200c390(M2C_UNK *, s32);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f144(void *, void *, u16, s32);
void target_0200f274(void *, u16);
void target_0201683c(void *);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_0203b2e8(void *);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_021e896c(void *, s32, s32);

void ov012_021e2f94_usa_point_update(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    target_0200aa2c(arg0 + 0x18E04, 0xC8);
    target_0200aa2c(arg0 + 0x1AA2C, 0xC8);
    target_0200f274(arg0 + 0x182EC, 0xFU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x18);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x1C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x183A0)) = point;
    }
}
