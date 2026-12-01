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
extern M2C_UNK * target_02012c1c();
extern s32 target_01ff8540();
extern s32 target_01ff8a38();
extern s32 target_0200811c();
extern s32 target_0200aa84();
extern s32 target_020310a4();
extern s32 target_02031458();
extern s32 target_021e3080();
extern s32 target_021f5e64();
extern s32 target_021f5f7c();
extern s8 * target_0200c3cc();
extern u16 target_0208a018();
extern u8 * target_021f1290();
extern u8 target_021a0ae4[];
extern u8 target_021a2760[];
extern u8 target_021a2bcc[];
extern u8 target_021a2c24[];
extern u8 target_021a2c88[];
extern u8 target_021a2c8c[];
extern u8 target_021a2c94[];
extern u8 target_021a2d24[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021ff914[];
extern u8 target_02202600[];
extern u8 target_02202c10[];
extern u8 target_02202c44[];
extern u8 target_022052c4[];
extern void * target_01ff81fc();
extern void * target_0208a060();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8364();
extern void target_01ff8398();
extern void target_01ff8488();
extern void target_01ff87cc();
extern void target_01ff89bc();
extern void target_0200136c();
extern void target_02005ba4();
extern void target_02005be0();
extern void target_02008e20();
extern void target_02009380();
extern void target_0200aa2c();
extern void target_0200aa6c();
extern void target_0200e560();
extern void target_0200ea20();
extern void target_0200ef44();
extern void target_0200f084();
extern void target_02011960();
extern void target_020167d0();
extern void target_020168f8();
extern void target_0202c25c();
extern void target_0202c45c();
extern void target_02039864();
extern void target_021f3434();
extern void target_021f3ae8();


void ov017_021f33b0_usa_ast(void *arg0)
{
  int iVar1;
  u32 new_var;
  target_0200136c((int *) ((u32) target_022052c4));
  if (((*((u8 *) (((int) arg0) + 0x1cd9c))) == '\0') && ((iVar1 = target_021e3080(arg0), iVar1 != 0)))
  {
    return;
  }
  new_var = (u32) target_021a0ae4;
  if ((*((u8 *) (((int) arg0) + 0x1cda5))) == '\0')
  {
    target_02008e20((void *) ((u32) target_021a0ae4), 0);
    return;
  }
  iVar1 = target_021f5e64(arg0);
  target_02009380((void *) new_var, *((int **) ((iVar1 * 4) + ((u32) target_02202c10))), 0, 0);
  return;
}



