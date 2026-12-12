/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameScene_021e8474 ov021_021e8474_usa_ghidra
#define DestroyArray target_020b6020
#define DestructImageBufferC target_02008c44
#define DestructWidget_02012898 target_02012898
#define FreeHeapLocked target_0200274c
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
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
extern s32 DestroySoundHandle();
extern s32 DestructWidget_02012898();
extern s32 DestructMicrogameRuntimeSceneBase();
extern u8 target_021ed894[];
extern u8 target_021ede50[];
extern u8 target_021edeb0[];
extern u8 target_021edfb0[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

undefined * DestructMicrogameScene_021e8474(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021ede50);
  *(undefined4 *)(arg0 + 0x461b0) = ((u32)target_021edfb0);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021edeb0);
  if (*(int *)(arg0 + 0x422ec) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422ec));
    *(undefined4 *)(arg0 + 0x422ec) = 0;
  }
  if (*(int *)(arg0 + 0x422f0) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422f0));
    *(undefined4 *)(arg0 + 0x422f0) = 0;
  }
  if (*(int *)(arg0 + 0x422fc) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422fc));
    *(undefined4 *)(arg0 + 0x422fc) = 0;
  }
  if (*(int *)(arg0 + 0x42300) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42300));
    *(undefined4 *)(arg0 + 0x42300) = 0;
  }
  if (*(int *)(arg0 + 0x4230c) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x4230c));
    *(undefined4 *)(arg0 + 0x4230c) = 0;
  }
  if (*(int *)(arg0 + 0x42310) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42310));
    *(undefined4 *)(arg0 + 0x42310) = 0;
  }
  if (*(int *)(arg0 + 0x4231c) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x4231c));
    *(undefined4 *)(arg0 + 0x4231c) = 0;
  }
  if (*(int *)(arg0 + 0x42320) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42320));
    *(undefined4 *)(arg0 + 0x42320) = 0;
  }
  DestructWidget_02012898((int)(arg0 + 0x4602c));
  DestroyArray((int)(arg0 + 0x450d8),10,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44f68));
  DestroyArray((int)(arg0 + 0x44c88),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44b18));
  DestroyArray((int)(arg0 + 0x44108),7,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43b48),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43588),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43138),3,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x42898),6,0x170,DestructWidget_02012898);
  DestroySoundHandle((int)(arg0 + 0x42890));
  DestroyArray((int)(arg0 + 0x42854),3,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x427dc),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42764),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42714),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x4269c),6,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x42688);
  DestructImageBufferC(arg0 + 0x42674);
  DestroyArray((int)(arg0 + 0x42624),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x425d4),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42584),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42534),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x424bc),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42444),6,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x42430);
  DestroyArray((int)(arg0 + 0x423f4),3,0x14,DestructImageBufferC);
  DestructImageBuffer(arg0 + 0x423cc);
  DestructImageBuffer(arg0 + 0x423a4);
  DestroyArray((int)(arg0 + 0x4232c),3,0x28,DestructImageBuffer);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021ed894));
  return arg0;
}

