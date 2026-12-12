/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnableIrqMask target_0209281c
#define HaltForever target_02094ec0
#define DGT_Hash1Reset target_0209986c
#define DGT_Hash1GetDigest_R target_02099974
#define PM_SetLCDPower target_0209c234
#define SetRequestQueue target_02245d60
#define FindNextHeaderLine target_02246144
#define CompareHeaderToken target_02246284
#define GetHeaderValue target_02246db0
#define StringToHex target_022489cc
#define ReadByteValue target_020a6338
#define DisableIrqMask target_0209284c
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
extern M2C_UNK * target_02245e14();
extern s32 target_0207a228();
extern s32 target_0207ac6c();
extern s32 EnableIrqMask();
extern s32 HaltForever();
extern s32 DGT_Hash1Reset();
extern s32 target_020998ac();
extern s32 DGT_Hash1GetDigest_R();
extern s32 PM_SetLCDPower();
extern s32 target_020a61c0();
extern s32 target_022409c8();
extern s32 SetRequestQueue();
extern s32 target_02245e6c();
extern s32 FindNextHeaderLine();
extern s32 target_02246214();
extern s32 CompareHeaderToken();
extern s32 target_02246354();
extern s32 target_02246acc();
extern s32 GetHeaderValue();
extern s32 target_02247158();
extern s32 target_022471a4();
extern s32 target_02247218();
extern s32 StringToHex();
extern s32 target_02248c8c();
extern s8 target_022460c8();
extern u8 ReadByteValue();
extern u8 target_0224f00c[];
extern u8 target_0224f010[];
extern u8 target_02251ed4[];
extern u8 target_02251edc[];
extern u8 target_02251ee8[];
extern u8 target_022557c4[];
extern u8 target_022557ec[];
extern u8 target_022557f4[];
extern u8 target_02255810[];
extern u8 target_02255848[];
extern u8 target_02255850[];
extern u8 target_02255854[];
extern u8 target_02255858[];
extern u8 target_0225585c[];
extern u8 target_02255868[];
extern u8 target_0225586c[];
extern u8 target_0225624c[];
extern u8 target_02256254[];
extern u8 target_02256294[];
extern u8 target_027fffa8[];
extern u8 target_04000130[];
extern void * target_02242908();
extern void * target_022438b4();
extern void target_0207a64c();
extern void target_0207a804();
extern void DisableIrqMask();
extern void target_02242820();
extern void target_02242854();
extern void target_022441c0();
extern void target_02244240();
extern void target_02244270();
extern void target_02244280();
extern void target_02245f0c();
extern void target_02245f6c();
extern void target_02245f80();
extern void target_02246050();
extern void target_0224606c();
extern void target_02246a78();
extern void target_022470a0();
extern void target_022471f0();
extern void target_0224720c();
extern void target_02247280();
extern void target_0224728c();
extern void target_022472a0();
extern void target_02247498();

int ov030_02246acc_usa_recovered_operand(undefined *arg0)

{
  target_02246a78(*(undefined **)(arg0 + 0x34));
  target_02246a78(*(undefined **)(arg0 + 0x38));
  if (*(int *)(arg0 + 0x20) != 0) {
    if (*(int *)(*(int *)(arg0 + 0x20) + 0x800) != 0) {
      (*(*(s32 (**)())target_02255858))(*(int *)(*(int *)(arg0 + 0x20) + 0x800));
    }
    (*(*(s32 (**)())target_02255858))(*(undefined4 *)(arg0 + 0x20));
  }
  (*(*(s32 (**)())target_02255858))(*(undefined4 *)(arg0 + 0x24));
  (*(*(s32 (**)())target_02255858))(arg0);
  return 1;
}
