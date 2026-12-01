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
extern M2C_UNK ** target_0200794c();
extern M2C_UNK ** target_0200dcd0();
extern M2C_UNK ** target_02011b80();
extern M2C_UNK ** target_02012908();
extern M2C_UNK ** target_02012b0c();
extern M2C_UNK ** target_02043f0c();
extern s32 * target_02034ca8();
extern s32 target_01ff8024();
extern s32 target_02005b70();
extern s32 target_02007eb0();
extern s32 target_0200cd04();
extern s32 target_02012898();
extern s32 target_02030964();
extern s32 target_020310a4();
extern s32 target_020310dc();
extern s32 target_02031458();
extern s32 target_02031498();
extern s32 target_0203237c();
extern s32 target_020345d4();
extern s32 target_02034e88();
extern s32 target_02037f5c();
extern s32 target_020b6384();
extern u16 target_0203127c();
extern u32 * target_0200b288();
extern u32 * target_0200b360();
extern u8 target_01ffe200[];
extern u8 target_02030fec();
extern u8 target_020b7d60[];
extern u8 target_020b7d94[];
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c0ea0[];
extern u8 target_020c0efc[];
extern u8 target_020c0f50[];
extern u8 target_020c0f5c[];
extern u8 target_020c0f68[];
extern u8 target_020c1424[];
extern u8 target_020c1474[];
extern u8 target_020c1478[];
extern u8 target_020c1628[];
extern u8 target_020c167c[];
extern u8 target_020c16bc[];
extern u8 target_020c16fc[];
extern u8 target_020c173c[];
extern u8 target_020c177c[];
extern u8 target_020c17bc[];
extern u8 target_020c17fc[];
extern u8 target_020c1998[];
extern u8 target_020c19f8[];
extern u8 target_020c1a68[];
extern u8 target_020c1a88[];
extern u8 target_020c1a94[];
extern u8 target_020c1aa4[];
extern u8 target_020c1ab4[];
extern u8 target_020c1ac0[];
extern u8 target_020c1acc[];
extern u8 target_020c1ad8[];
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a9c[];
extern u8 target_021a0aa8[];
extern u8 target_021a0ab4[];
extern u8 target_021a0ae4[];
extern void * target_01ff81fc();
extern void * target_02005b54();
extern void * target_02008c44();
extern void * target_0200fe84();
extern void * target_0200feb4();
extern void * target_0201168c();
extern void * target_02011758();
extern void * target_02012a90();
extern void * target_020322c4();
extern void * target_020435b8();
extern void * target_0204364c();
extern void * target_02043d54();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8364();
extern void target_02001304();
extern void target_0200136c();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002878();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005ba4();
extern void target_02007930();
extern void target_02007a08();
extern void target_02007a24();
extern void target_02007a58();
extern void target_02007c60();
extern void target_02008c18();
extern void target_02008dec();
extern void target_02008e20();
extern void target_0200910c();
extern void target_02009380();
extern void target_02009ecc();
extern void target_0200aff0();
extern void target_0200d49c();
extern void target_0200d78c();
extern void target_0200d814();
extern void target_0200ea20();
extern void target_0200ef44();
extern void target_0200f350();
extern void target_02010eb0();
extern void target_020116a4();
extern void target_020118bc();
extern void target_02011960();
extern void target_0201683c();
extern void target_02016854();
extern void target_02016fac();
extern void target_02028464();
extern void target_0203378c();
extern void target_02034480();
extern void target_02034c58();
extern void target_02034dec();
extern void target_02034e08();
extern void target_02034f8c();
extern void target_02035ad4();
extern void target_02043798();
extern void target_02044530();
extern void target_0208b14c();
extern void target_02091f04();
extern void target_02091fa4();
extern void target_02092014();
extern void target_02092154();
extern void target_0209216c();
extern void target_020921d0();
extern void target_02092210();
extern void target_02092228();
extern void target_0209228c();
extern void target_02093e28();
extern void target_02095568();
extern void target_020955c4();
extern void target_020b5f70();
extern void target_020b6020();

int main_020345d4_usa_recovered_types(undefined *arg0)

{
  uchar uVar1;
  int iVar2;
  int iVar3;
  int arg1;
  
  if (*(int *)(arg0 + 4) == 0) {
    return 0;
  }
  iVar3 = 0;
  arg1 = 0;
  do {
    iVar2 = target_02030964(*(int *)(arg0 + 4),arg1);
    if (iVar2 != 0) {
      uVar1 = target_02030fec(*(int *)(arg0 + 4),arg1);
      if (uVar1 == '\x02') {
        iVar3 = iVar3 + 4;
      } else {
        iVar3 = iVar3 + 1;
      }
      iVar3 = iVar3 + *(int *)(arg0 + 0x117c);
    }
    arg1 = arg1 + 1;
  } while (arg1 < 0xf);
  return iVar3;
}
