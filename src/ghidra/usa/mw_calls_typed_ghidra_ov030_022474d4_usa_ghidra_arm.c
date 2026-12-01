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
extern u8 target_0225624c[];
extern u8 target_02256254[];
extern u8 target_02256258[];
extern void target_022470a0();
extern void target_02247498();

void ov030_022474d4_usa_ghidra(int arg0,undefined *arg1)

{
  uint uVar1;
  
  uVar1 = (*(u32 *)target_0225624c) + 1 & 7;
  if (uVar1 == (*(u32 *)(target_0225624c+0x4))) {
    target_022470a0(0,*(int *)((*(u32 *)(target_0225624c+0x4)) * 8 + ((u32)target_02256254)));
    target_02247498(*(undefined **)((*(u32 *)(target_0225624c+0x4)) * 8 + ((u32)target_02256258)));
    (*(u32 *)(target_0225624c+0x4)) = (*(u32 *)(target_0225624c+0x4)) + 1 & 7;
  }
  if (*(int *)arg1 == 0) {
    return;
  }
  *(int *)((*(u32 *)target_0225624c) * 8 + ((u32)target_02256254)) = arg0;
  *(undefined4 *)((*(u32 *)target_0225624c) * 8 + ((u32)target_02256258)) = *(undefined4 *)arg1;
  *(undefined4 *)arg1 = 0;
  (*(u32 *)target_0225624c) = uVar1;
  return;
}

