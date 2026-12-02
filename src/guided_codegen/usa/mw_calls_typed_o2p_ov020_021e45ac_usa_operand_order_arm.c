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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern M2C_UNK ** target_02012838_a1(M2C_UNK **);
extern M2C_UNK ** target_02012908_a1(M2C_UNK **);
extern s32 target_01ff8024_a1(void *);
extern s32 target_01ff80b4_a3(s32 *, s32, s32);
extern s32 target_01ff9ca0_a1(s32);
extern s32 target_01ffae74_a1(s32);
extern s32 target_01ffd2b8_a1(void **);
extern s32 target_01ffdd64_a1(u8 *);
extern s32 target_01ffddbc_a1(u8 *);
extern s32 target_01ffde14_a1(u8 *);
extern s32 target_0200274c_a1(s32);
extern s32 target_02005b54_a1(s32);
extern s32 target_02005b70_a1(s32);
extern s32 target_02005fb0_a3(s32, s32, s32);
extern s32 target_02006014_a2(s32, s32);
extern s32 target_02007a24_a3(s32, s32, s32);
extern s32 target_02007a40_a5(s32, s32, s32, s32, s32);
extern s32 target_02007eb0_a1(s32);
extern s32 target_02008fac_a3(s32, s32, s32);
extern s32 target_02008fc8_a5(s32, s32, s32, s32, s32);
extern s32 target_0200c4b8_a5(s32, s32, s32, s32, s32);
extern s32 target_0200cd04_a1(s32);
extern s32 target_0200feb4_a1(s32);
extern s32 target_02011758();
extern s32 target_02011758_a1(s32);
extern s32 target_02012198_a5(s32, s32, s32, s32, s8);
extern s32 target_02012898();
extern s32 target_02012898_a1(s32);
extern s32 target_0202a688_a4(s32, s32, s32, s16);
extern s32 target_0202c25c_a1(s32);
extern s32 target_02034408_a2(s32, s32);
extern s32 target_0203d6e4();
extern s32 target_02093140_a6(void *, M2C_UNK *, s32, void *, s32, s32);
extern s32 target_020933e0_a1(s32);
extern s32 target_02093410_a1(void *);
extern s32 target_020934dc_a1(s32);
extern s32 target_021e1980_a1(s32 *);
extern s32 target_021e4870_a0(void);
extern s32 target_021e4c80_a0(void);
extern u32 * target_01ff81fc_a1(u32 *);
extern u32 * target_0200794c_a1(u32 *);
extern u32 * target_02008c44_a1(u32 *);
extern u32 * target_021de8a0_a1(u32 *);
extern u32 target_020059d8_a1(u32);
extern u64 target_020b3f68_a2(s32, s32);
extern u64 target_020b4174_a2(u32, u32);
extern u8 * target_02033344_a1(u8 *);
extern u8 target_01ffe200[];
extern u8 target_0202a48c_a3(M2C_UNK *, s32, s32);
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a84[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c38[];
extern u8 target_021a2c44[];
extern u8 target_021a2c54[];
extern u8 target_021a2c6c[];
extern u8 target_021a2c70[];
extern u8 target_021a2c78[];
extern u8 target_021a2c80[];
extern u8 target_021a2d24[];
extern u8 target_021a57a6[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021e761c[];
extern u8 target_021e763c[];
extern u8 target_021e7664[];
extern u8 target_021e76ce[];
extern u8 target_021e76d8[];
extern u8 target_021e77e0[];
extern u8 target_021e790c[];
extern u8 target_021e7a94[];
extern u8 target_021e7cbc[];
extern void * target_01ff9bc0_a1(void *);
extern void * target_02011f90_a1(void *);
extern void * target_02033220_a1(void *);
extern void * target_02035084_a2(void *, void *);
extern void * target_0203553c_a2(void *, void *);
extern void * target_0203d4f4();
extern void target_01ff81c4_a1(u32);
extern void target_01ff87cc_a3(void *, s32, s32);
extern void target_01ff87e8_a4(void *, s32, s32, s32);
extern void target_01ffae8c_a1(void **);
extern void target_020022b0_a1(u32);
extern void target_02002878_a0(void);
extern void target_02005b84_a2(s32, s32);
extern void target_02005ba4_a0(void);
extern void target_02005bb0_a0(void);
extern void target_02005e68_a1(void *);
extern void target_02007930_a1(u32);
extern void target_02007d10_a5(void *, s32, s32, void *, s32);
extern void target_020086c4_a2(s32, s32);
extern void target_02008c18_a1(u32);
extern void target_02008ddc_a3(void *, s16, s32);
extern void target_02008e20_a2(void *, u16);
extern void target_0200a90c_a1(void *);
extern void target_0200aa2c_a2(void *, s16);
extern void target_0200d75c_a6(s16, u8, s32, s32, s32, s32);
extern void target_0200d78c_a7(s16, u8, u8, s32, s32, s32, s32);
extern void target_0200d7bc_a8(void *, u16, s16, s16, s16, u8, u8, s16);
extern void target_0200d814_a1(void *);
extern void target_0200ea20_a2(void *, s32);
extern void target_0200f274_a2(void *, u16);
extern void target_02010eb0_a2(void *, void *);
extern void target_020114b0_a8(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
extern void target_020116a4_a2(void *, s32);
extern void target_020118bc_a4(void *, s32, s32, s32);
extern void target_0202a478_a4(M2C_UNK *, s32, s32, s8);
extern void target_020343f4_a1(s32);
extern void target_02037bd4_a5(s32, void *, u8, s32, s32);
extern void target_0203d36c_a3(void *, void *, s32);
extern void target_0203d4b8_a2(void *, void *);
extern void target_0208c230_a1(void **);
extern void target_0208c240_a2(s32, s32);
extern void target_0208c2dc_a1(s32 *);
extern void target_020b5f70_a5(void *, s32, s32, void *, void *);
extern void target_020b6020_a4(void *, s32, s32, void *);
extern void target_021e089c_a2(u32, u32);
extern void target_021e08a8_a1(void *);
extern void target_021e32a8_a1(void *);
extern void target_021e32fc_a1(void *);
extern void target_021e3cc0_a1(void *);
extern void target_021e4034_a1(void *);
extern void target_021e41c4_a1(void *);
extern void target_021e45ac_a2(void *, s32);
extern void target_021e490c();
extern void target_021e4de0_a1(u32);
extern void target_021e4e04_a1(u32);
extern void target_021e4e28_a1(void *);
extern void target_021e5384_a3(M2C_UNK *, void *, s32);
extern void target_021e53e0_a5(void *, u32, s32, u32, u32);

void ov020_021e45ac_usa_operand_order(void *arg0,int arg1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  
  iVar3 = 0;
  iVar2 = *(int *)((int)arg0 + 0x41204) + arg1;
  *(int *)((int)arg0 + 0x41204) = iVar2;
  uVar4 = target_020b3f68_a2(((int)(iVar2 + ((uint)(iVar2 >> 0xb) >> 0x14)) >> 0xc & 0xffffU) >> 2,3);
  do {
    uVar1 = *(undefined2 *)(&(*(u8 *)target_021e761c) + (int)(uVar4 >> 0x20) * 8 + iVar3 * 2);
    iVar2 = (iVar3 + 0xf5) * 2;
    *(undefined2 *)((*(s32 *)(target_021a0a6c+0x10)) + iVar2) = uVar1;
    iVar3 = iVar3 + 1;
    *(undefined2 *)((*(s32 *)(target_021a0a6c+0x28)) + iVar2) = uVar1;
  } while (iVar3 < 4);
  return;
}
