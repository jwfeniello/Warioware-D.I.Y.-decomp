/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameRuntimeSceneBase ov020_021deef0_usa_fields
#define DestructControlWithVirtualCleanup target_02012838_a1
#define DestructWidget_02012898 target_02012898_a1
#define DestructWidgetList_02012908 target_02012908_a1
#define ConstructResource target_0200794c_a1
#define DestroyArray target_020b6020_a4
#define DestroySoundHandle target_02005b70_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructImageBufferC target_02008c44_a1
#define DestructWidget_0203d6e4 target_0203d6e4
#define ConstructMicrogameRuntime target_01ff9ca0_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define DestroyEditorSubResources target_02033344_a1
#define DestructSceneControlBaseMembers target_0203553c_a2
#define FreeSoundDataBuffers target_02005e68_a1
#define ShutdownSceneThread target_021e08a8_a1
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
extern M2C_UNK ** DestructControlWithVirtualCleanup(M2C_UNK **);
extern M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern s32 ConstructMicrogameRuntime(s32);
extern s32 DestroySoundHandle(s32);
extern s32 DestroyMemberAt20(s32);
extern s32 target_02012898();
extern s32 DestructWidget_02012898(s32);
extern s32 DestructWidget_0203d6e4();
extern u32 * DestructImageBuffer(u32 *);
extern u32 * ConstructResource(u32 *);
extern u32 * DestructImageBufferC(u32 *);
extern u8 * DestroyEditorSubResources(u8 *);
extern u8 target_020ca010[];
extern u8 target_021e7cbc[];
extern void * DestructSceneControlBaseMembers(void *, void *);
extern void FreeSoundDataBuffers(void *);
extern void DestroyArray(void *, s32, s32, void *);
extern void ShutdownSceneThread(void *);

void * DestructMicrogameRuntimeSceneBase(void *arg0,void *arg1)

{
  int iVar1;
  
  iVar1 = *(int *)arg1;
  *(int *)arg0 = iVar1;
  { int fieldOffset = *(int *)(*(int *)arg0 + -0xc); unsigned fieldValue = *(volatile unsigned *)((int)arg1 + 0x1c); *(undefined4 *)((int)arg0 + fieldOffset) = fieldValue; }
  *(undefined4 *)((int)arg0 + 0x38) = ((u32)target_021e7cbc);
  ShutdownSceneThread(arg0);
  FreeSoundDataBuffers((void *)((u32)target_020ca010));
  DestroySoundHandle((int)arg0 + 0x411d0);
  DestroySoundHandle((int)arg0 + 0x411c8);
  DestroySoundHandle((int)arg0 + 0x411c0);
  DestroyEditorSubResources((uchar *)((int)arg0 + 0x3f824));
  ConstructMicrogameRuntime((int)arg0 + 0xd640);
  DestroySoundHandle((int)arg0 + 0xd624);
  DestroyMemberAt20((int)arg0 + 0xd588);
  DestructWidget_02012898((int)arg0 + 0xd3f4);
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xd318));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xd23c));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xd160));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xd084));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcfa8));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcecc));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcdf0));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcd14));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcc38));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xcb5c));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xca80));
  DestructControlWithVirtualCleanup((int **)((int)arg0 + 0xc9a4));
  DestroyArray((void *)((int)arg0 + 0xbe04),8,0x174,DestructWidget_0203d6e4);
  DestroyArray((void *)((int)arg0 + 0x7844),0x30,0x174,DestructWidget_0203d6e4);
  DestructWidget_02012898((int)arg0 + 0x76d4);
  DestructWidget_02012898((int)arg0 + 0x7564);
  DestructWidget_02012898((int)arg0 + 0x73f4);
  DestructWidget_02012898((int)arg0 + 0x7284);
  DestructWidget_02012898((int)arg0 + 0x7114);
  DestructWidgetList_02012908((int **)((int)arg0 + 0x703c));
  DestroyArray((void *)((int)arg0 + 0x6d5c),2,0x170,target_02012898);
  DestructWidgetList_02012908((int **)((int)arg0 + 0x6c84));
  DestructWidgetList_02012908((int **)((int)arg0 + 0x6bac));
  DestroyArray((void *)((int)arg0 + 0x675c),3,0x170,target_02012898);
  DestructWidgetList_02012908((int **)((int)arg0 + 0x6684));
  DestroyArray((void *)((int)arg0 + 0x2d04),0x28,0x170,target_02012898);
  DestructWidgetList_02012908((int **)((int)arg0 + 0x2c2c));
  DestructWidget_02012898((int)arg0 + 0x2abc);
  DestructWidget_02012898((int)arg0 + 0x294c);
  DestructWidget_02012898((int)arg0 + 0x27dc);
  DestructWidgetList_02012908((int **)((int)arg0 + 0x2704));
  DestructWidgetList_02012908((int **)((int)arg0 + 0x262c));
  DestructImageBufferC((uint *)((int)arg0 + 0x2618));
  DestructImageBufferC((uint *)((int)arg0 + 0x2604));
  DestructImageBufferC((uint *)((int)arg0 + 0x25f0));
  ConstructResource((uint *)((int)arg0 + 0x25e4));
  ConstructResource((uint *)((int)arg0 + 0x25d8));
  ConstructResource((uint *)((int)arg0 + 0x25cc));
  ConstructResource((uint *)((int)arg0 + 0x25c0));
  ConstructResource((uint *)((int)arg0 + 0x25b4));
  ConstructResource((uint *)((int)arg0 + 0x25a8));
  DestructImageBuffer((uint *)((int)arg0 + 0x2580));
  DestructImageBuffer((uint *)((int)arg0 + 0x2558));
  DestructImageBuffer((uint *)((int)arg0 + 0x2530));
  DestructImageBuffer((uint *)((int)arg0 + 0x2508));
  DestructSceneControlBaseMembers(arg0,(void *)((int)arg1 + 4));
  return arg0;
}

