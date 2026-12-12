/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchAround target_0220e254
#define SearchDifferentChannel target_0220e340
#define SearchStealth target_0220e468
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define OS_GetMacAddress target_02094c8c
#define HaltForever target_02094ec0
#define WaitRtcCommand_c66c target_0209c6e8
#define strncmp target_020ab684
#define WriteBasicHeader target_02211a28
#define ParseHttpResponse target_0221214c
#define ReadU16Value target_020a6360
#define DC_InvalidateRange target_02093df0
#define FillWords_02095524 target_02095524
#define Copy32 target_02095540
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define RestartSearch target_0220e124
/* NAMES END */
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
extern s32 target_02084af0();
extern s32 target_02084c60();
extern s32 target_020856c0();
extern s32 target_020871c0();
extern s32 target_02087204();
extern s32 target_02092cbc();
extern s32 target_02092cfc();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 OS_GetMacAddress();
extern s32 target_02094ca8();
extern s32 HaltForever();
extern s32 WaitRtcCommand_c66c();
extern s32 target_020a6238();
extern s32 target_020a627c();
extern s32 strncmp();
extern s32 target_0220c614();
extern s32 target_0220cdc0();
extern s32 target_0220ce54();
extern s32 target_0220ced0();
extern s32 target_0220cf60();
extern s32 target_0220d6a8();
extern s32 target_0220db74();
extern s32 target_0220eba8();
extern s32 target_0220ecd8();
extern s32 target_0220ed10();
extern s32 target_0220ed38();
extern s32 target_0220ed84();
extern s32 target_0220eda8();
extern s32 target_0220f0b4();
extern s32 target_0220f28c();
extern s32 target_0220f58c();
extern s32 target_0220feac();
extern s32 target_02210150();
extern s32 target_022106ec();
extern s32 WriteBasicHeader();
extern s32 target_02211d64();
extern s32 target_02211ea4();
extern s32 ParseHttpResponse();
extern s32 target_0221434c();
extern s32 target_0221573c();
extern s32 target_02215780();
extern s32 target_022157d0();
extern u16 ReadU16Value();
extern u32 target_0220ca70();
extern u8 target_0220c5e4();
extern u8 target_0220cb6c();
extern u8 target_0220d4d4();
extern u8 target_0220dae0();
extern u8 target_0220dd0c();
extern u8 target_0220e204();
extern u8 SearchAround();
extern u8 target_0220e2f8();
extern u8 SearchDifferentChannel();
extern u8 SearchStealth();
extern u8 target_0220e64c();
extern u8 target_0220e710();
extern u8 target_0224bc24[];
extern u8 target_0224bc2c[];
extern u8 target_0224bc34[];
extern u8 target_0224bd08[];
extern u8 target_0224f1c0[];
extern u8 target_0224f29c[];
extern u8 target_0224f2ac[];
extern u8 target_0224f2dc[];
extern u8 target_0224f2ec[];
extern u8 target_0224f4b8[];
extern u8 target_0224f4d0[];
extern u8 target_02252720[];
extern u8 target_02252734[];
extern u8 target_02252744[];
extern u8 target_02252750[];
extern u8 target_027ffe0c[];
extern u8 target_027ffe10[];
extern void * target_0220c7f0();
extern void * target_0220c9b8();
extern void target_020780d0();
extern void target_02078160();
extern void target_0207a9a8();
extern void DC_InvalidateRange();
extern void FillWords_02095524();
extern void Copy32();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void target_0209efa0();
extern void target_0220c894();
extern void target_0220ca8c();
extern void target_0220d0e0();
extern void target_0220d1d0();
extern void target_0220e088();
extern void RestartSearch();
extern void target_02211974();

int ov030_0220dfc4_usa_connection_state(void)

{
  byte bVar1;
  undefined *arg0;
  int uVar2;
  int iVar3;
  
  arg0 = target_0220c9b8(0x10);
  uVar2 = target_0220ca70();
  iVar3 = target_020856c0();
  if (uVar2 == 2 && iVar3 == 3) {
    bVar1 = target_0220e204(arg0);
    uVar2 = (uint)bVar1;
  }
  else if (uVar2 == 6) {
    bVar1 = target_0220e64c(arg0,uVar2);
    uVar2 = (uint)bVar1;
  }
  else if (iVar3 == 3 || iVar3 == 6) {
    bVar1 = target_0220e64c(arg0,uVar2);
    uVar2 = (uint)bVar1;
    if (uVar2 != 7) {
      if (uVar2 == 3) {
        bVar1 = SearchAround(arg0);
        uVar2 = (uint)bVar1;
      }
      else if (uVar2 == 4) {
        bVar1 = SearchDifferentChannel(arg0);
        uVar2 = (uint)bVar1;
      }
      else if (uVar2 == 5) {
        bVar1 = SearchStealth(arg0);
        uVar2 = (uint)bVar1;
      }
    }
  }
  return uVar2;
}
