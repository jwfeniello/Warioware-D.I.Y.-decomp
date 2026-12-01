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
extern s32 target_020017cc();
extern s32 target_020076b4();
extern s32 target_02027d34();
extern s32 target_02027ed0();
extern s32 target_0208fd10();
extern s32 target_0209281c();
extern s32 target_02094564();
extern s32 target_02094790();
extern s32 target_02094be8();
extern s32 target_02098d78();
extern s32 target_02098dc0();
extern s32 target_0209a95c();
extern s32 target_0209d428();
extern s32 target_020a8cb0();
extern s32 target_020aaedc();
extern s32 target_020b4174();
extern u32 target_02001d1c();
extern u8 target_020bfdd0[];
extern u8 target_020c88a0[];
extern u8 target_0219f920[];
extern u8 target_021a2cd4[];
extern u8 target_027e0021[];
extern u8 target_04000000[];
extern u8 target_04000008[];
extern u8 target_0400000a[];
extern u8 target_0400000c[];
extern u8 target_0400000e[];
extern u8 target_04000010[];
extern u8 target_04000014[];
extern u8 target_04000018[];
extern u8 target_0400001c[];
extern u8 target_04000050[];
extern u8 target_04000060[];
extern u8 target_04000208[];
extern u8 target_04000304[];
extern u8 target_04000540[];
extern u8 target_04001000[];
extern u8 target_04001008[];
extern u8 target_0400100a[];
extern u8 target_0400100c[];
extern u8 target_0400100e[];
extern u8 target_04001010[];
extern u8 target_04001014[];
extern u8 target_04001018[];
extern u8 target_0400101c[];
extern u8 target_04001050[];
extern void * target_02001e74();
extern void ** target_02001dd4();
extern void ** target_02001e58();
extern void *** target_0200180c();
extern void target_02000ef0();
extern void target_02001114();
extern void target_02001140();
extern void target_0200138c();
extern void target_0200147c();
extern void target_02001590();
extern void target_020017e4();
extern void target_02001820();
extern void target_02001840();
extern void target_02001c0c();
extern void target_02001c20();
extern void target_02001e14();
extern void target_02002620();
extern void target_02002730();
extern void target_0200274c();
extern void target_0200283c();
extern void target_02002878();
extern void target_0208fbc0();
extern void target_0208fbc4();
extern void target_0208fd44();
extern void target_0208fd80();
extern void target_0208fdc8();
extern void target_0208fe30();
extern void target_0208ff8c();
extern void target_0209021c();
extern void target_0209036c();
extern void target_0209046c();
extern void target_02090518();
extern void target_020906f0();
extern void target_020909b8();
extern void target_020909d8();
extern void target_02090a80();
extern void target_02090af0();
extern void target_02090b70();
extern void target_02090e70();
extern void target_02091324();
extern void target_020914a4();
extern void target_020915d8();
extern void target_02091670();
extern void target_02091698();
extern void target_0209264c();
extern void target_02093e28();
extern void target_0209528c();
extern void target_02095568();
extern void target_02098a70();
extern void target_02098a98();
extern void target_02098f14();
extern void target_02099220();
extern void target_0209c4ac();
extern void target_020a78d0();
extern void target_020a8c44();
extern void target_020a8c64();
extern void target_020b68d0();

void main_02002620_usa_object_state(undefined *arg0,int arg1)

{
  int iVar1;
  int iVar2;
  
  int obj=*(int *)(arg0+0x28);
  iVar1 = ((int (**)())*(int*)obj)[0](obj,arg1);
  *(int *)(arg0 + 0x24) = iVar1;
  *(undefined **)(iVar1 + 0x10) = arg0;
  *(int *)(*(int *)(arg0 + 0x24) + 0x14) = arg1;
  iVar1 = 0;
  do {
    *(undefined4 *)(*(int *)(arg0 + 0x24) + iVar1 * 4 + 0x18) =
         *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c);
    iVar2 = iVar1 + 1;
    *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 8);
  return;
}
