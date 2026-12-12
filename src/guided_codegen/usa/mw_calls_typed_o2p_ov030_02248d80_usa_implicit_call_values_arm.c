/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HttpCreateRequest target_022464ec
#define OperatorDelete_02092d24 target_02092d24
#define UnsignedLongLongDivide target_020b3f00
#define GetHeaderField target_02246ebc
#define DownloadDecodeBase64 target_022490c4
#define FormatDecimalWidth target_0224a764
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
extern M2C_UNK * HttpCreateRequest();
extern s32 target_0205a414();
extern s32 target_020765b8();
extern s32 target_0207682c();
extern s32 target_02092cfc();
extern s32 OperatorDelete_02092d24();
extern s32 UnsignedLongLongDivide();
extern s32 target_02214378();
extern s32 target_022163b8();
extern s32 target_02245cac();
extern s32 target_02245cd0();
extern s32 target_02245d44();
extern s32 GetHeaderField();
extern s32 target_02246fc0();
extern s32 target_02248f04();
extern s32 target_02248f4c();
extern s32 target_02248fa4();
extern s32 target_02248fb0();
extern s32 target_02248fcc();
extern s32 DownloadDecodeBase64();
extern s32 target_02249588();
extern s32 target_02249994();
extern s32 target_02249d3c();
extern s32 target_0224a620();
extern s32 FormatDecimalWidth();
extern s32 target_0224b160();
extern u32 target_0224b920();
extern u32 target_0224bb54();
extern u32 target_0224bbac();
extern u8 target_0224f104[];
extern u8 target_0224f120[];
extern u8 target_0224f12c[];
extern u8 target_0224f13c[];
extern u8 target_02252108[];
extern u8 target_02252128[];
extern u8 target_02252134[];
extern u8 target_0225213c[];
extern u8 target_02252148[];
extern u8 target_02252150[];
extern u8 target_02252158[];
extern u8 target_02252160[];
extern u8 target_02252168[];
extern u8 target_02252170[];
extern u8 target_02252178[];
extern u8 target_02252180[];
extern u8 target_02252188[];
extern u8 target_02252190[];
extern u8 target_022521a0[];
extern u8 target_022521a8[];
extern u8 target_022521ac[];
extern u8 target_022521b8[];
extern u8 target_02256694[];
extern u8 target_02256698[];
extern u8 target_0225669c[];
extern u8 target_022566a0[];
extern u8 target_022566a4[];
extern u8 target_022566ac[];
extern u8 target_022566b0[];
extern u8 target_022566b4[];
extern u8 target_022566bc[];
extern u8 target_022566c8[];
extern u8 target_022566d4[];
extern u8 target_022566e8[];
extern u8 target_02256700[];
extern u8 target_0225671c[];
extern u8 target_02256740[];
extern u8 target_02256748[];
extern u8 target_0225677c[];
extern u8 target_02256788[];
extern u8 target_022567a0[];
extern u8 target_022568b0[];
extern u8 target_022568c0[];
extern void target_02076614();
extern void target_0207663c();
extern void target_02076664();
extern void target_0207668c();
extern void target_020766b4();
extern void target_020766dc();
extern void target_02076870();
extern void target_02249638();
extern void target_02249968();
extern void target_0224a668();
extern void target_0224a708();
extern void target_0224a720();
extern void target_0224a734();
extern void target_0224a74c();
extern void target_0224a758();
extern void target_0224b108();
extern void target_0224b248();
extern void target_0224bc04();

void ov030_02248d80_usa_implicit_call_values(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(iVar1 * 4 + ((u32)target_022566bc)) != 0) {
      (*(*(s32 (**)())target_022566b4))(*(int *)(iVar1 * 4 + ((u32)target_022566bc)));
      *(undefined4 *)(iVar1 * 4 + ((u32)target_022566bc)) = 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  return;
}
