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
extern s32 target_0201dc28();
extern s32 target_02027ae0();
extern s32 target_02027b5c();
extern s32 target_0202c054();
extern s32 target_02040094();
extern s32 target_0220247c();
extern s8 * target_0200c3cc();
extern u8 target_0219f010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2bec[];
extern u8 target_021a2c24[];
extern u8 target_021a2c34[];
extern u8 target_021a2c98[];
extern u8 target_021a2ca8[];
extern u8 target_021a2d24[];
extern u8 target_021a2d5f[];
extern u8 target_021a5955[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021e63a4[];
extern u8 target_021e6434[];
extern u8 target_021e6514[];
extern u8 target_021ea1a8[];
extern u8 target_021ecd00[];
extern u8 target_022055f8[];
extern u8 target_022084dc[];
extern void * target_02008c44();
extern void * target_0201eb90();
extern void target_01ff8364();
extern void target_0200136c();
extern void target_0200274c();
extern void target_02005ba4();
extern void target_02008c18();
extern void target_02008dec();
extern void target_02008fac();
extern void target_02008fe0();
extern void target_02009380();
extern void target_0200aa2c();
extern void target_0200c390();
extern void target_0200e47c();
extern void target_0200e4a4();
extern void target_0200ea20();
extern void target_0200ee2c();
extern void target_0200ef44();
extern void target_0200ef78();
extern void target_0200f084();
extern void target_0200f144();
extern void target_0200f274();
extern void target_02011960();
extern void target_02018384();
extern void target_0201d7d0();
extern void target_0201d820();
extern void target_0201d94c();
extern void target_0201d954();
extern void target_0201db08();
extern void target_0201dba4();
extern void target_0202bff0();
extern void target_02035ad4();
extern void target_02037bd4();
extern void target_020387d4();
extern void target_02038ca0();
extern void target_0203b2e8();
extern void target_020422a8();
extern void target_02042790();
extern void target_02043ae4();
extern void target_021e2464();
extern void target_021e2d8c();
extern void target_021e3118();
extern void target_021e3244();
extern void target_021e452c();
extern void target_021e7208();
extern void target_021e787c();
extern void target_021e7c8c();
extern void target_021e896c();
extern void target_021e9488();
extern void target_021fb9c4();
extern void target_021fd248();
extern void target_021fd420();
extern void target_021fd478();
extern void target_021fdb18();
extern void target_0220185c();
extern void target_02201b00();
extern void target_02201bec();
extern void target_02201cac();
extern void target_02201e48();
extern void target_02202018();
extern void target_022021d4();
extern void target_022025a8();

void ov005_022017cc_usa_mode_action(undefined * slot_0)

{

  
  (*(u8 *)(target_0219f010+0xd3)) = 0;
  target_020387d4(slot_0);
  return;
}
