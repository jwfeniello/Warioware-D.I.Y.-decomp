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
extern M2C_UNK ** target_02002090();
extern M2C_UNK ** target_02011b80();
extern M2C_UNK ** target_02012908();
extern M2C_UNK ** target_02043f0c();
extern s32 target_02005b70();
extern s32 target_0200cd04();
extern s32 target_02012898();
extern u8 target_020c19f8[];
extern void * target_01ff81fc();
extern void * target_02008c44();
extern void * target_0204364c();
extern void target_02035ad4();

undefined *main_0203553c_usa_ast(undefined *arg0, undefined *arg1)
{
  int iVar1;
  unsigned long new_var;
  iVar1 = (*((int *) arg0) = *((int *) arg1));
  new_var = iVar1;
  *((undefined4 *) (arg0 + (*((int *) (new_var + (-0xc)))))) = *((undefined4 *) (arg1 + 0x14));
  *((undefined4 *) (arg0 + 0x38)) = (u32) target_020c19f8;
  target_02035ad4(arg0);
  target_0204364c(arg0 + 0x23e8);
  target_02008c44(arg0 + 0x238c);
  target_01ff81fc(arg0 + 0x2364);
  target_01ff81fc(arg0 + 0x233c);
  target_02043f0c(arg0 + 0xedc);
  target_02005b70((int) (arg0 + 0xed4));
  target_0200cd04((int) (arg0 + 0xe38));
  target_02005b70((int) (arg0 + 0xe0c));
  target_0200cd04((int) (arg0 + 0xd70));
  target_02005b70((int) (arg0 + 0xd44));
  target_0200cd04((int) (arg0 + 0xca8));
  target_02012898((int) (arg0 + 0xb14));
  target_02012898((int) (arg0 + 0x9a4));
  target_02012898((int) (arg0 + 0x834));
  target_02012898((int) (arg0 + 0x6c4));
  target_02012898((int) (arg0 + 0x554));
  target_02012898((int) (arg0 + 0x3e4));
  target_02012898((int) (arg0 + 0x274));
  target_02012908(arg0 + 0x19c);
  target_02005b70((int) (arg0 + 0x128));
  target_02005b70((int) (arg0 + 0x120));
  target_02011b80(arg0 + 0x38);
  target_02002090(arg0, arg1 + 8);
  return arg0;
}



