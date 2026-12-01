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
extern s32 target_02005b70();
extern s32 target_02012898();
extern s32 target_021deef0();
extern u8 target_021efe54[];
extern u8 target_021f0504[];
extern u8 target_021f0564[];
extern u8 target_021f0664[];
extern void * target_01ff81fc();
extern void * target_02008c44();
extern void target_0200274c();
extern void target_020b6020();

extern void target_02002878(void *);
undefined * ov025_021e8864_usa_deleting(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021f0504);
  *(undefined4 *)(arg0 + 0x44ffc) = ((u32)target_021f0664);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021f0564);
  if (*(int *)(arg0 + 0x422ec) != 0) {
    target_0200274c(*(int *)(arg0 + 0x422ec));
    *(undefined4 *)(arg0 + 0x422ec) = 0;
  }
  if (*(int *)(arg0 + 0x422f0) != 0) {
    target_0200274c(*(int *)(arg0 + 0x422f0));
    *(undefined4 *)(arg0 + 0x422f0) = 0;
  }
  if (*(int *)(arg0 + 0x422fc) != 0) {
    target_0200274c(*(int *)(arg0 + 0x422fc));
    *(undefined4 *)(arg0 + 0x422fc) = 0;
  }
  if (*(int *)(arg0 + 0x42300) != 0) {
    target_0200274c(*(int *)(arg0 + 0x42300));
    *(undefined4 *)(arg0 + 0x42300) = 0;
  }
  if (*(int *)(arg0 + 0x4230c) != 0) {
    target_0200274c(*(int *)(arg0 + 0x4230c));
    *(undefined4 *)(arg0 + 0x4230c) = 0;
  }
  if (*(int *)(arg0 + 0x42310) != 0) {
    target_0200274c(*(int *)(arg0 + 0x42310));
    *(undefined4 *)(arg0 + 0x42310) = 0;
  }
  target_02005b70((int)(arg0 + 0x44ff0));
  target_020b6020((int)(arg0 + 0x442ec),9,0x170,target_02012898);
  target_020b6020((int)(arg0 + 0x43e9c),3,0x170,target_02012898);
  target_02012898((int)(arg0 + 0x43d2c));
  target_02012898((int)(arg0 + 0x43bbc));
  target_02012898((int)(arg0 + 0x43a4c));
  target_02012898((int)(arg0 + 0x438dc));
  target_02012898((int)(arg0 + 0x4376c));
  target_02012898((int)(arg0 + 0x435fc));
  target_02012898((int)(arg0 + 0x4348c));
  target_02012898((int)(arg0 + 0x4331c));
  target_02012898((int)(arg0 + 0x431ac));
  target_02012898((int)(arg0 + 0x4303c));
  target_02012898((int)(arg0 + 0x42ecc));
  target_02012898((int)(arg0 + 0x42d5c));
  target_020b6020((int)(arg0 + 0x4290c),3,0x170,target_02012898);
  target_02008c44(arg0 + 0x428f8);
  target_02008c44(arg0 + 0x428e4);
  target_02008c44(arg0 + 0x428d0);
  target_02008c44(arg0 + 0x428bc);
  target_02008c44(arg0 + 0x428a8);
  target_02008c44(arg0 + 0x42894);
  target_02008c44(arg0 + 0x42880);
  target_02008c44(arg0 + 0x4286c);
  target_02008c44(arg0 + 0x42858);
  target_02008c44(arg0 + 0x42844);
  target_02008c44(arg0 + 0x42830);
  target_02008c44(arg0 + 0x4281c);
  target_02008c44(arg0 + 0x42808);
  target_02008c44(arg0 + 0x427f4);
  target_02008c44(arg0 + 0x427e0);
  target_02008c44(arg0 + 0x427cc);
  target_02008c44(arg0 + 0x427b8);
  target_02008c44(arg0 + 0x427a4);
  target_020b6020((int)(arg0 + 0x4272c),6,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x42664),10,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x4259c),10,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x424d4),10,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x4240c),10,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x423a8),5,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x42344),5,0x14,target_02008c44);
  target_01ff81fc(arg0 + 0x4231c);
  target_021deef0(arg0,((u32)target_021efe54));
  target_02002878(arg0);
    return arg0;
}
