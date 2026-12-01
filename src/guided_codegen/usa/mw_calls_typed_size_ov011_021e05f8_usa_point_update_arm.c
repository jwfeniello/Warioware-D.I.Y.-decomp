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
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e34e0;
extern M2C_UNK target_021e34fc;
extern M2C_UNK target_021e5b20;
extern M2C_UNK target_021e5bd4;
extern M2C_UNK target_021e5e98;
extern M2C_UNK target_021e5ef8;
extern M2C_UNK target_021e5f68;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern u64 target_020b3f68_pair();
s32  target_01ff80b4_a4(M2C_UNK *, s32, s32, s32);
s32 target_01ff80b4(M2C_UNK *, s32, s32);
s32 target_02012898(void *);
s32 target_020b3f68(s32, s32);
void  target_0200aa2c_a3(void *, s16, s32);
void  target_0200aa2c_a4(void *, s16, s32, s32);
void  target_0200d814_a3(void *, s32, s32);
void  target_0200ea20_a3(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_0200f274_a3(void *, u16, s32);
void  target_021e0318_a4(void *, s16, s16, s32);
void  target_021e3190_a3(void *, u8, s32);
void * target_02005b54(void *);
void * target_02008c44(void *);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02011f90(void *);
void * target_02035084(void *, void *);
void * target_021de4e0(void *);
void target_0200138c(void *);
void target_02001c34(void *);
void target_0200274c(void);
void target_02005ba4(void *, s32);
void target_02005f8c(void *, s32);
void target_02008c18(void *);
void target_0200aa2c(void *, s16);
void target_0200c390(M2C_UNK *, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_0208c3d0(void **, s32, s8);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_021e0318(void *, s16, s16);
void target_021e17ac(void *, s16, s16, s32);
void target_021e3190(void *, u8);

void ov011_021e05f8_usa_point_update(void *arg0, s32 arg1) {
    u8 outgoing_0;

    target_0200d814(arg1 + 0x24);
    target_02005f8c(&target_020ca010, 0x10);
    outgoing_0 = 1;
    target_02012198(arg0 + 0x146B4, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5b20, s32 *, 0x48);
        point.y = VOL_FIELD(&target_021e5b20, s32 *, 0x4C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x14768)) = point;
    }
}
