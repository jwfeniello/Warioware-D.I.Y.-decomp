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
extern u8 target_021eee60[];
extern u8 target_021f00e8[];
extern u8 target_021f0148[];
extern u8 target_021f0248[];
extern void * target_01ff81fc();
extern void * target_02008c44();
extern void target_0200274c();
extern void target_020b6020();

undefined * ov023_021e839c_usa_ghidra(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021f00e8);
  *(undefined4 *)(arg0 + 0x4606c) = ((u32)target_021f0248);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021f0148);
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
  if (*(int *)(arg0 + 0x4231c) != 0) {
    target_0200274c(*(int *)(arg0 + 0x4231c));
    *(undefined4 *)(arg0 + 0x4231c) = 0;
  }
  if (*(int *)(arg0 + 0x42320) != 0) {
    target_0200274c(*(int *)(arg0 + 0x42320));
    *(undefined4 *)(arg0 + 0x42320) = 0;
  }
  target_02005b70((int)(arg0 + 0x46060));
  target_02012898((int)(arg0 + 0x45ec0));
  target_02012898((int)(arg0 + 0x45d50));
  target_02012898((int)(arg0 + 0x45be0));
  target_02012898((int)(arg0 + 0x45a70));
  target_02012898((int)(arg0 + 0x45900));
  target_02012898((int)(arg0 + 0x45790));
  target_02012898((int)(arg0 + 0x45610));
  target_02012898((int)(arg0 + 0x454a0));
  target_02012898((int)(arg0 + 0x45330));
  target_02012898((int)(arg0 + 0x451c0));
  target_02012898((int)(arg0 + 0x45050));
  target_02012898((int)(arg0 + 0x44e94));
  target_02012898((int)(arg0 + 0x44d24));
  target_020b6020((int)(arg0 + 0x448d4),3,0x170,target_02012898);
  target_020b6020((int)(arg0 + 0x44314),4,0x170,target_02012898);
  target_020b6020((int)(arg0 + 0x43ec4),3,0x170,target_02012898);
  target_02012898((int)(arg0 + 0x43d54));
  target_020b6020((int)(arg0 + 0x43794),4,0x170,target_02012898);
  target_020b6020((int)(arg0 + 0x43344),3,0x170,target_02012898);
  target_020b6020((int)(arg0 + 0x432f4),4,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x4318c),0x12,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x42fd4),0x16,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x42d18),0x23,0x14,target_02008c44);
  target_020b6020((int)(arg0 + 0x428f4),0x35,0x14,target_02008c44);
  target_01ff81fc(arg0 + 0x428cc);
  target_020b6020((int)(arg0 + 0x4232c),0x24,0x28,target_01ff81fc);
  target_021deef0(arg0,((u32)target_021eee60));
  return arg0;
}

