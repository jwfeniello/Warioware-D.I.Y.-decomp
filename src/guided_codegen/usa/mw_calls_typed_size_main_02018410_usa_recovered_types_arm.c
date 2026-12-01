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
extern s32 target_020011ec();
extern s32 target_0200b738();
extern s32 target_02017914();
extern s32 target_02018a0c();
extern s32 target_02018ba0();
extern s32 target_02018be8();
extern s32 target_02019878();
extern s32 target_0201aa14();
extern s32 target_0201bebc();
extern s32 target_02093934();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern s32 target_0209b2dc();
extern u16 target_02019234();
extern u32 target_02018578();
extern u32 target_02018d64();
extern u32 target_02018dc0();
extern u32 target_0201966c();
extern u32 target_0201996c();
extern u32 target_0201c350();
extern u32 target_0208f6f8();
extern u32 target_020b757c;
extern u32 target_020ba9c2;
extern u32 target_020c09b8;
extern u8 * target_02018080();
extern void * target_020196a0();
extern void * target_020196e4();
extern void * target_02019710();
extern void target_02002730();
extern void target_0200b7d4();
extern void target_02017370();
extern void target_020175e4();
extern void target_02017828();
extern void target_02017858();
extern void target_02017a84();
extern void target_02017b60();
extern void target_02017ba8();
extern void target_02017e8c();
extern void target_0201856c();
extern void target_020186dc();
extern void target_02018774();
extern void target_020187e4();
extern void target_02018934();
extern void target_02018b30();
extern void target_02018c00();
extern void target_0201a85c();
extern void target_0201a9e8();
extern void target_0201abac();
extern void target_0201aef4();
extern void target_0201b32c();
extern void target_0201bbc4();
extern void target_0201c3c8();
extern void target_0201c6ac();
extern void target_0201cd90();
extern void target_02093e28();
extern void target_0209561c();
extern void target_020956d8();
extern void target_020a63b4();
extern void target_020a6680();
extern void target_020a8c44();
extern void target_020b5f70();

void main_02018410_usa_recovered_types(undefined *arg0)

{
  uint uVar1;
  undefined1 auStack_208 [512];
  
  *(int *)(arg0 + 0x1030) = *(int *)(arg0 + 0x1030) + 1;
  if ((((struct { unsigned char flag:1; } *)&arg0[0x1034])->flag) != 0) {
    uVar1 = 0;
    if (0x22 < *(int *)(arg0 + 0x1030)) {
      target_02017914(arg0,(int)auStack_208,0x200);
      target_02017ba8(arg0 + 0x30,auStack_208);
      uVar1 = *(uint *)(arg0 + 0xfb8);
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    if (0xff < (int)uVar1) {
      uVar1 = 0xff;
    }
    target_02017e8c(arg0 + 0xfd4,uVar1 & 0xff);
  }
  return;
}
