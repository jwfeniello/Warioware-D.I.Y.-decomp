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
extern s32 target_02005c10();
extern s32 target_02012974();
extern s32 target_021dfbf0();
extern u8 target_021ee598[];
extern u8 target_021eeb54[];
extern u8 target_021eebb4[];
extern u8 target_021eecb4[];
extern void * target_01ff81fc();
extern void * target_02008ce4();
extern void target_020027ec();
extern void target_02002918();
extern void target_020b6c44();

undefined * ov024_021e9560_eur_ghidra(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021eeb54);
  *(undefined4 *)(arg0 + 0x461b0) = ((u32)target_021eecb4);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021eebb4);
  if (*(int *)(arg0 + 0x422ec) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x422ec) = 0;
  }
  if (*(int *)(arg0 + 0x422f0) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x422f0) = 0;
  }
  if (*(int *)(arg0 + 0x422fc) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x422fc) = 0;
  }
  if (*(int *)(arg0 + 0x42300) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x42300) = 0;
  }
  if (*(int *)(arg0 + 0x4230c) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x4230c) = 0;
  }
  if (*(int *)(arg0 + 0x42310) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x42310) = 0;
  }
  if (*(int *)(arg0 + 0x4231c) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x4231c) = 0;
  }
  if (*(int *)(arg0 + 0x42320) != 0) {
    target_020027ec();
    *(undefined4 *)(arg0 + 0x42320) = 0;
  }
  target_02012974(arg0 + 0x4602c);
  target_020b6c44(arg0 + 0x450d8,10,0x170,target_02012974);
  target_02012974(arg0 + 0x44f68);
  target_020b6c44(arg0 + 0x44c88,2,0x170,target_02012974);
  target_02012974(arg0 + 0x44b18);
  target_020b6c44(arg0 + 0x44108,7,0x170,target_02012974);
  target_020b6c44(arg0 + 0x43b48,4,0x170,target_02012974);
  target_020b6c44(arg0 + 0x43588,4,0x170,target_02012974);
  target_020b6c44(arg0 + 0x43138,3,0x170,target_02012974);
  target_020b6c44(arg0 + 0x42898,6,0x170,target_02012974);
  target_02005c10(arg0 + 0x42890);
  target_020b6c44(arg0 + 0x42854,3,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x427dc,6,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x42764,6,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x42714,4,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x4269c,6,0x14,target_02008ce4);
  target_02008ce4(arg0 + 0x42688);
  target_02008ce4(arg0 + 0x42674);
  target_020b6c44(arg0 + 0x42624,4,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x425d4,4,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x42584,4,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x42534,4,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x424bc,6,0x14,target_02008ce4);
  target_020b6c44(arg0 + 0x42444,6,0x14,target_02008ce4);
  target_02008ce4(arg0 + 0x42430);
  target_020b6c44(arg0 + 0x423f4,3,0x14,target_02008ce4);
  target_01ff81fc(arg0 + 0x423cc);
  target_01ff81fc(arg0 + 0x423a4);
  target_020b6c44(arg0 + 0x4232c,3,0x28,target_01ff81fc);
  target_021dfbf0(arg0,((u32)target_021ee598));
  target_02002918(arg0);
  return arg0;
}

