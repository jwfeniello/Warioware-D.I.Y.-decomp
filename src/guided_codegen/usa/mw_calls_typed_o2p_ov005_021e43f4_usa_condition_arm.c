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
extern M2C_UNK * target_020263b8();
extern s32 target_02001248();
extern s32 target_0200604c();
extern s32 target_0201dc28();
extern s32 target_020ab40c();
extern s32 target_020b18b4();
extern s32 target_020b18dc();
extern s32 target_020b1ab8();
extern s8 * target_0200c3cc();
extern u32 * target_0200b288();
extern u32 * target_0200b360();
extern u32 target_0203f134();
extern u32 target_02203820();
extern u8 target_0202649c();
extern u8 target_020437b0();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b3c[];
extern u8 target_021a2b90[];
extern u8 target_021a2d5f[];
extern u8 target_021a4d24[];
extern u8 target_021cb82c[];
extern u8 target_022039e4[];
extern u8 target_02203a4a[];
extern u8 target_02203aac[];
extern u8 target_02203c18[];
extern u8 target_02203d00[];
extern u8 target_02204fa0[];
extern u8 target_02205fa0[];
extern u8 target_02206000[];
extern u8 target_02206058[];
extern u8 target_02206188[];
extern u8 target_02206794[];
extern u8 target_022067d4[];
extern u8 target_02206814[];
extern u8 target_02206854[];
extern u8 target_02206894[];
extern u8 target_02206928[];
extern u8 target_022069a8[];
extern u8 target_02206a28[];
extern u8 target_02206c38[];
extern u8 target_02206cf8[];
extern u8 target_02206db8[];
extern u8 target_02207070[];
extern u8 target_02207630[];
extern u8 target_02207c30[];
extern u8 target_022082b0[];
extern u8 target_022082b4[];
extern u8 target_022082c0[];
extern u8 target_022082d0[];
extern u8 target_022082e0[];
extern u8 target_022082f0[];
extern u8 target_02208300[];
extern u8 target_02208310[];
extern u8 target_02208320[];
extern u8 target_02208330[];
extern u8 target_02208344[];
extern u8 target_02208354[];
extern u8 target_02208368[];
extern u8 target_0220837c[];
extern u8 target_02208384[];
extern u8 target_0220838c[];
extern u8 target_0220839c[];
extern u8 target_022083b0[];
extern u8 target_022083c4[];
extern u8 target_022083dc[];
extern u8 target_022083f0[];
extern u8 target_02208408[];
extern u8 target_0220841c[];
extern u8 target_02208428[];
extern u8 target_0220843c[];
extern void * target_0203a888();
extern void * target_021e3c0c();
extern void target_01ff82f0();
extern void target_01ff87cc();
extern void target_0200136c();
extern void target_0200274c();
extern void target_02002840();
extern void target_02003b50();
extern void target_02003e9c();
extern void target_02005f30();
extern void target_0200620c();
extern void target_02007f08();
extern void target_020085c0();
extern void target_020088e0();
extern void target_02008ddc();
extern void target_02008e20();
extern void target_02009380();
extern void target_02009770();
extern void target_0200aa2c();
extern void target_0200aff0();
extern void target_0200c2e0();
extern void target_0200d49c();
extern void target_0200d78c();
extern void target_0200d814();
extern void target_0200ea20();
extern void target_0200ef44();
extern void target_0200f084();
extern void target_0200f274();
extern void target_0200f5a4();
extern void target_0200f610();
extern void target_0200f67c();
extern void target_0200f790();
extern void target_0200f7ac();
extern void target_0200f7ec();
extern void target_0200f828();
extern void target_0200f858();
extern void target_0200f888();
extern void target_02010eb0();
extern void target_020114b0();
extern void target_020118bc();
extern void target_02011960();
extern void target_02035678();
extern void target_0203734c();
extern void target_02039948();
extern void target_0203ac8c();
extern void target_0203d88c();
extern void target_02040a8c();
extern void target_02040bd0();
extern void target_02040c04();
extern void target_02042af0();
extern void target_02042b08();
extern void target_02042b20();
extern void target_02042b3c();
extern void target_02042b54();
extern void target_02042b6c();
extern void target_02042b98();
extern void target_02042bc4();
extern void target_02042bf4();
extern void target_02042c20();
extern void target_02043688();
extern void target_02043aa0();
extern void target_0208b098();
extern void target_0209528c();
extern void target_021e3ba4();
extern void target_021e3bb0();
extern void target_021e3bd0();
extern void target_021e3bf0();
extern void target_021e3c24();
extern void target_021e3c58();
extern void target_021e452c();
extern void target_021e5cbc();
extern void target_021fa520();
extern void target_021fa5b0();
extern void target_021fa784();
extern void target_021fb7d8();
extern void target_021fb894();
extern void target_021fc004();
extern void target_021fc26c();
extern void target_021fc71c();
extern void target_021fc840();
extern void target_021fcbf4();
extern void target_021fce78();
extern void target_021ff514();
extern void target_021ffc6c();
extern void target_021fff34();
extern void target_02201128();
extern void target_022017e8();
extern void target_02201844();
extern void target_0220185c();
extern void target_02201974();
extern void target_02201a5c();
extern void target_02201b84();
extern void target_02201bec();
extern void target_02201cac();
extern void target_02201d80();
extern void target_02201e48();
extern void target_02202574();
extern void target_022025a8();
extern void target_0220276c();
extern void target_02202800();

void ov005_021e43f4_usa_condition(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 1) {
    target_0220185c(arg0,0xd,1,0);
    target_0220185c(arg0,0xe,0,1);
  }
  if (0 < *(int *)(arg0 + 0x25e0)) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + -1;
  }
  if (*(int *)(arg0 + 0x25e0) == 0) {
    {
        int choice;
        switch (arg0[0x25df]) {
        default:
            choice = 0;
            break;
        case 0:
            choice = 1;
            break;
        }
        target_0220185c(arg0, choice, 1, 0);
    }
    target_0220185c(arg0,0xe,0,1);
  }
  target_021e452c(arg0,0x700b2,0x700b0);
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}
