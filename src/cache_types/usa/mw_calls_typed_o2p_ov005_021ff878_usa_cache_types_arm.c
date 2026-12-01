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
extern s32 target_020199fc();
extern s32 target_02019c64();
extern s32 target_0201d91c();
extern s32 target_0201daf4();
extern s32 target_0201dc28();
extern s32 target_0201dc60();
extern s32 target_0201dc78();
extern s32 target_0201dfa8();
extern s32 target_0201dffc();
extern s32 target_0201e050();
extern s32 target_0201e16c();
extern s32 target_02027ae0();
extern s32 target_02027b5c();
extern s32 target_0202878c();
extern s32 target_0202da58();
extern s32 target_020400d8();
extern s32 target_021ea9f4();
extern s32 target_021fa288();
extern s32 target_021fe940();
extern s32 target_021fea1c();
extern s32 target_021ff568();
extern s32 target_021ff5a0();
extern s32 target_021ff998();
extern s32 target_0220137c();
extern s32 target_0220247c();
extern s32 target_0220286c();
extern s32 target_02202b54();
extern s32 target_02202b90();
extern s8 * target_0200c084();
extern s8 * target_0200c3cc();
extern u32 target_0201e1ac();
extern u32 target_0201e204();
extern u8 target_0201dc54();
extern u8 target_0201de8c();
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b84[];
extern u8 target_021a2bc8[];
extern u8 target_021a2d5f[];
extern u8 target_021a5d24[];
extern u8 target_021e5a34();
extern u8 target_02204fa0[];
extern u8 target_022055f8[];
extern u8 target_02205640[];
extern u8 target_02205fa0[];
extern u8 target_02206060[];
extern void * target_0201eb90();
extern void target_01ff87cc();
extern void target_02005ba4();
extern void target_02005bb0();
extern void target_0200aa2c();
extern void target_0200c250();
extern void target_0200ea20();
extern void target_020186dc();
extern void target_02018744();
extern void target_0201896c();
extern void target_02018c48();
extern void target_0201d7d0();
extern void target_0201d820();
extern void target_0201d94c();
extern void target_0201d954();
extern void target_0201db08();
extern void target_0201dba4();
extern void target_0201dd94();
extern void target_0201de60();
extern void target_0201def8();
extern void target_02037bd4();
extern void target_02038290();
extern void target_02038514();
extern void target_02038600();
extern void target_020386ec();
extern void target_020387d4();
extern void target_02041490();
extern void target_02041bbc();
extern void target_02042694();
extern void target_02042c20();
extern void target_020b68d0();
extern void target_021e3ba4();
extern void target_021e9e20();
extern void target_021fb020();
extern void target_021fb9c4();
extern void target_021fc004();
extern void target_021fc26c();
extern void target_021fc71c();
extern void target_021fcb2c();
extern void target_021fd248();
extern void target_021fd420();
extern void target_021fd478();
extern void target_021fdb18();
extern void target_021fecd8();
extern void target_021fee74();
extern void target_021ff3b8();
extern void target_021ff514();
extern void target_021ff5e0();
extern void target_021ff694();
extern void target_021ff748();
extern void target_021ff878();
extern void target_021ff8f0();
extern void target_021ff934();
extern void target_021ffbb4();
extern void target_021ffc0c();
extern void target_021ffddc();
extern void target_021fff00();
extern void target_021fff34();
extern void target_0220185c();
extern void target_02201974();
extern void target_02201a5c();
extern void target_02201b00();
extern void target_02201bec();
extern void target_02201cac();
extern void target_02201e48();
extern void target_022025a8();

void ov005_021ff878_usa_cache_types(undefined *arg0)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *(int *)(arg0 + 0x39fac);
  uVar1 = 0;
  do {
    *(undefined1 *)(iVar2 + uVar1) = *(undefined1 *)(uVar1 + ((u32)target_021a2d5f));
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x13);
  *(undefined1 *)(*(int *)(arg0 + 0x39fac) + 0x12) = (*(unsigned char *)(target_02204fa0+0x2));
  target_021ff5e0(arg0,0,*(undefined **)(arg0 + 0x39fac),0x20);
  target_021ff694(arg0,0,*(int *)(arg0 + 0x39fb0),0x20);
  return;
}
