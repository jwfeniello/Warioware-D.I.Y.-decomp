/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructMicrogameScene_021e8998 ov024_021e8998_usa_deleting
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructImageBufferC target_02008c44
#define FreeHeapLocked target_0200274c
#define DestructImageBuffer target_01ff81fc
#define DestructControlWithVirtualCleanup target_02012838
#define DestroySoundHandle target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define OperatorDelete_02002878 target_02002878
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
extern M2C_UNK ** DestructControlWithVirtualCleanup();
extern s32 DestroySoundHandle();
extern s32 DestructWidget_02012898();
extern s32 DestructMicrogameRuntimeSceneBase();
extern u8 target_021f05ac[];
extern u8 target_021f149c[];
extern u8 target_021f14fc[];
extern u8 target_021f15fc[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

extern void OperatorDelete_02002878(void *);
undefined * DeletingDestructMicrogameScene_021e8998(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021f149c);
  *(undefined4 *)(arg0 + 0x46308) = ((u32)target_021f15fc);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021f14fc);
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
  DestroySoundHandle((int)(arg0 + 0x462fc));
  DestructWidget_02012898((int)(arg0 + 0x4618c));
  DestructWidget_02012898((int)(arg0 + 0x4601c));
  DestructWidget_02012898((int)(arg0 + 0x45eac));
  DestructWidget_02012898((int)(arg0 + 0x45d3c));
  DestructWidget_02012898((int)(arg0 + 0x45bcc));
  DestructControlWithVirtualCleanup(arg0 + 0x45ad8);
  DestructWidget_02012898((int)(arg0 + 0x45968));
  DestructWidget_02012898((int)(arg0 + 0x457f8));
  DestroyArray((int)(arg0 + 0x45518),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x453a8));
  DestructWidget_02012898((int)(arg0 + 0x45238));
  DestroyArray((int)(arg0 + 0x44f58),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44de8));
  DestructWidget_02012898((int)(arg0 + 0x44c78));
  DestructWidget_02012898((int)(arg0 + 0x44b08));
  DestructWidget_02012898((int)(arg0 + 0x44998));
  DestroyArray((int)(arg0 + 0x44894),0xd,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x44880);
  DestroyArray((int)(arg0 + 0x44768),7,0x28,DestructImageBuffer);
  DestructWidget_02012898((int)(arg0 + 0x445d8));
  DestructWidget_02012898((int)(arg0 + 0x44468));
  DestroyArray((int)(arg0 + 0x44188),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44018));
  DestructWidget_02012898((int)(arg0 + 0x43ea8));
  DestroyArray((int)(arg0 + 0x438e8),4,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x43778));
  DestructWidget_02012898((int)(arg0 + 0x43608));
  DestroyArray((int)(arg0 + 0x43328),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x431b8));
  DestroyArray((int)(arg0 + 0x42d68),3,0x170,DestructWidget_02012898);
  DestructImageBufferC(arg0 + 0x42d54);
  DestructImageBufferC(arg0 + 0x42d40);
  DestroyArray((int)(arg0 + 0x42ca0),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42c78),2,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42bd8),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42bb0),2,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42afc),9,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42a5c),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42750),0x27,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42354),0x33,0x14,DestructImageBufferC);
  DestructImageBuffer(arg0 + 0x4232c);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021f05ac));
  OperatorDelete_02002878(arg0);
    return arg0;
}
