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
extern s32 * target_02012908();
extern s32 * target_0203553c();
extern s32 target_02005b70();
extern s32 target_0200cd04();
extern s32 target_02012198();
extern s32 target_02012898();
extern s32 target_02031e90();
extern s32 target_020346e8();
extern s32 target_02039814();
extern s32 target_0208e9f8();
extern s32 target_021e0a34();
extern s32 target_021ed3c8();
extern s32 target_021f4430();
extern s32 target_021f4464();
extern s32 target_021f44b0();
extern s32 target_021f4778();
extern s32 target_021f78e4();
extern s32 target_021f7928();
extern s32 target_021f7940();
extern s32 target_021f79a0();
extern s32 target_021f79c0(int);
extern s32 target_021f7a8c();
extern u32 * target_01ff81fc();
extern u32 * target_02008c44();
extern u32 * target_02046c20();
extern u32 target_02039a64();
extern u32 target_021f7958();
extern u64 target_020b3f68();
extern u8 * target_0200c3cc();
extern u8 target_020c94f4[];
extern u8 target_0219f010[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b75[];
extern u8 target_021a2bf4[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c0c[];
extern u8 target_021a2c1c[];
extern u8 target_021a2c24[];
extern u8 target_021f78a0();
extern u8 target_021fef78[];
extern u8 target_021fef80[];
extern u8 target_021fef88[];
extern u8 target_021fef92[];
extern u8 target_021fef9c[];
extern u8 target_021fefb0[];
extern u8 target_021fefbc[];
extern u8 target_021fefcc[];
extern u8 target_021fefdc[];
extern u8 target_0220a244[];
extern u8 target_0220ad1c[];
extern u8 target_0220aea0[];
extern u8 target_0220b0a0[];
extern u8 target_0220b29c[];
extern u8 target_0220b39c[];
extern u8 target_0220b5de[];
extern u8 target_0220b5e0[];
extern void ** target_02045da8();
extern void target_02002878();
extern void target_02005ba4();
extern void target_0200906c();
extern void target_0200aa2c();
extern void target_0200d730();
extern void target_0200d814();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200f084();
extern void target_02011960();
extern void target_02034728();
extern void target_0203984c();
extern void target_0208c368();
extern void target_0208c3d0();
extern void target_0208c3f0();
extern void target_020956d8();
extern void target_020b6020();
extern void target_021eeb3c();
extern void target_021f3560();
extern void target_021f3698();
extern void target_021f374c();
extern void target_021f38f0();
extern void target_021f39e0();
extern void target_021f3af0();
extern void target_021f3c7c();
extern void target_021f41a4();
extern void target_021f42e8();
extern void target_021f4510();
extern void target_021f4620();
extern void target_021f46b4();
extern void target_021f4af8();
extern void target_021f5ba0();
extern void target_021f6550();
extern void target_021f6df4();
extern void target_021f6f18();
extern void target_021f706c();
extern void target_021f719c();
extern void target_021f7588();
extern void target_021f75bc();

void ov018_021f3af0_usa_display_update(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((*(s32 *)target_021a2c24) == 1) {
    bVar1 = target_021ed3c8((*(s32 *)target_021a2c1c),(*(s32 *)target_021a2bfc));
    if (bVar1) {
      target_0200ea20(param_1 + 0xb844,1);
    }
    else {
      target_0200ea20(param_1 + 0xb844,0);
    }
    *(byte *)(param_1 + 0xb134) = *(byte *)(param_1 + 0xb134) | 0x80;
    target_02011960((void *)(param_1 + 0xb6d4),0,2);
    target_0200ea20(param_1 + 0xb91c,0);
    target_0200ea20(param_1 + 0xba8c,0);
    if((*(s32 *)target_021a2c24)!=1)iVar2=0;else iVar2=2;
    target_02011960((void *)(param_1 + 0xbbfc),0,iVar2);
    target_0200ea20(param_1 + 0xbe44,0);
    target_0200ea20(param_1 + 0xbfb4,0);
    return;
  }
  iVar2 = target_021f79c0(param_1);
  if (iVar2 == 0) {
    target_02011960((void *)(param_1 + 0xb6d4),0,2);
  }
  iVar2 = target_021f7a8c(param_1,(*(s32 *)target_021a2bfc));
  if (iVar2 == 0) {
    target_0200ea20(param_1 + 0xb91c,0);
    target_0200ea20(param_1 + 0xba8c,0);
    target_02011960((void *)(param_1 + 0xbbfc),0,2);
    target_0200ea20(param_1 + 0xbe44,0);
    target_0200ea20(param_1 + 0xbfb4,0);
    return;
  }
  target_02011960((void *)(param_1 + 0xbbfc),0,0);
  return;
}
