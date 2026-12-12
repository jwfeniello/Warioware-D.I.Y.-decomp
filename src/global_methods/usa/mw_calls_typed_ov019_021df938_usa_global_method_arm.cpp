/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructMicrogameEditorScene_021df938 ov019_021df938_usa_global_method
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestructWidgetParts_0203237c target_0203237c
#define DestroySoundHandle target_02005b70
#define FreeHeapLocked target_0200274c
#define ConstructResource target_0200794c
#define FreeImageBufferB target_02012b0c
#define DestroyMemberAt20 target_0200cd04
#define DestroyEditorSubResources target_02033344
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define ConstructMicrogameRuntime target_01ff9ca0
#define FreeTextStringBuffer target_0200c05c
#define DestructSceneControlBaseMembers target_0203553c
#define OperatorDelete_02002878 target_02002878
#define FreeResourceSlot target_0200c390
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
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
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
extern "C" M2C_UNK ** ConstructResource(...);
extern "C" M2C_UNK ** DestructWidgetList_02012908(...);
extern "C" M2C_UNK ** FreeImageBufferB(...);
extern "C" M2C_UNK ** DestroySceneObject(...);
extern "C" M2C_UNK ** DestructTextPanel(...);
extern "C" s32 ConstructMicrogameRuntime(...);
extern "C" s32 DestroySoundHandle(...);
extern "C" s32 DestroyMemberAt20(...);
extern "C" s32 DestructWidget_02012898(...);
extern "C" s32 DestructWidgetParts_0203237c(...);
extern "C" u8 target_0220be54[];
extern "C" u8 target_0220c104[];
extern "C" u8 target_0220c164[];
extern "C" u8 target_0220c1d4[];
extern "C" void * DestructImageBuffer(...);
extern "C" void * DestructImageBufferC(...);
extern "C" void * FreeTextStringBuffer(...);
extern "C" void * DestroyEditorSubResources(...);
extern "C" void * DestructSceneControlBaseMembers(...);
extern "C" void FreeHeapLocked(...);
extern "C" void OperatorDelete_02002878(...);
extern "C" void FreeResourceSlot(...);
extern "C" void DestroyArray(...);

struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 target_021a2760;
extern "C" undefined * DeletingDestructMicrogameEditorScene_021df938(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_0220c104);
  *(undefined4 *)(arg0 + 0x5fedc) = ((u32)target_0220c1d4);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_0220c164);
  if (*(int *)(arg0 + 0x24c8) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24c8) = 0;
  }
  if (*(int *)(arg0 + 0x24cc) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24cc) = 0;
  }
  if (*(int *)(arg0 + 0x24d0) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24d0) = 0;
  }
  if (*(int *)(arg0 + 0x24d4) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x24d4) = 0;
  }
  target_021a2760.method_0200c390((s32)(0x14));
  target_021a2760.method_0200c390((s32)(0x15));
  FreeTextStringBuffer(arg0 + 0x5fe90);
  DestroyEditorSubResources(arg0 + 0x5ed08);
  DestroyEditorSubResources(arg0 + 0x5db80);
  ConstructMicrogameRuntime(arg0 + 0x2b99c);
  FreeImageBufferB(arg0 + 0x2b8f8);
  FreeImageBufferB(arg0 + 0x2b878);
  DestructTextPanel(arg0 + 0x2b424);
  DestructWidget_02012898(arg0 + 0x2b2b4);
  DestroySoundHandle(arg0 + 0x2b298);
  DestroyMemberAt20(arg0 + 0x2b1fc);
  DestroySceneObject(arg0 + 0x2ade8);
  DestroyArray(arg0 + 0x27468,0x28,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x27390);
  DestroyArray(arg0 + 0x25e00,0xf,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x24870,0xf,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x232e0,0xf,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x23000,2,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x22f28);
  DestroyArray(arg0 + 0x22db8,1,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x21828,0xf,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x21750);
  DestructWidgetList_02012908(arg0 + 0x21678);
  DestructWidgetList_02012908(arg0 + 0x215a0);
  DestroyArray(arg0 + 0x212c0,2,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x20a20,6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x20948);
  DestroyArray(arg0 + 0x1f978,0xb,0x170,DestructWidget_02012898);
  DestructWidgetParts_0203237c(arg0 + 0x1f860);
  DestructWidgetList_02012908(arg0 + 0x1f788);
  DestroyArray(arg0 + 0x1f618,1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1f540);
  DestructWidgetParts_0203237c(arg0 + 0x1f428);
  DestructWidgetParts_0203237c(arg0 + 0x1f310);
  DestroyArray(arg0 + 0x1eec0,3,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1ede8);
  DestroyArray(arg0 + 0x1e6b8,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1e5e0);
  DestroyArray(arg0 + 0x1deb0,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1ddd8);
  DestroyArray(arg0 + 0x1d538,6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1d460);
  DestroyArray(arg0 + 0x1cd30,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1cc58);
  DestroyArray(arg0 + 0x1c528,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1c450);
  DestroyArray(arg0 + 0x1b5f0,10,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x1b518);
  DestroyArray(arg0 + 0x185a8,0x21,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x18148,4,0x118,DestructWidgetParts_0203237c);
  DestructWidgetList_02012908(arg0 + 0x18070);
  DestroyArray(arg0 + 0x17940,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x17868);
  DestroyArray(arg0 + 0x16898,0xb,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x167c0);
  DestroyArray(arg0 + 0x15510,0xd,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x15438);
  DestroyArray(arg0 + 0x148b8,8,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x147e0);
  DestroyArray(arg0 + 0x12840,0x16,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x12768);
  DestroyArray(arg0 + 0x11d58,7,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x11c80);
  DestroyArray(arg0 + 0x11b10,1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x11a38);
  DestroyArray(arg0 + 0x118c8,1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x117f0);
  DestroyArray(arg0 + 0x110c0,5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x10fe8);
  DestructWidgetParts_0203237c(arg0 + 0x10ed0);
  DestroyArray(arg0 + 0xff00,0xb,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xfe28);
  DestructWidgetParts_0203237c(arg0 + 0xfd10);
  DestroyArray(arg0 + 0xf8c0,3,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xf7e8);
  DestructWidgetParts_0203237c(arg0 + 0xf6d0);
  DestructWidgetParts_0203237c(arg0 + 0xf5b8);
  DestroyArray(arg0 + 0xf448,1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xf370);
  DestroyArray(arg0 + 0xedb0,4,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xecd8);
  DestructWidgetList_02012908(arg0 + 0xec00);
  DestructWidgetParts_0203237c(arg0 + 0xeae8);
  DestroyArray(arg0 + 0xd9a8,0xc,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xd8d0);
  DestroyArray(arg0 + 0xaad0,0x20,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0xa9f8);
  DestroyArray(arg0 + 0x9468,0xf,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x7ed8,0xf,0x170,DestructWidget_02012898);
  DestructWidget_02012898(arg0 + 0x7d68);
  DestroySoundHandle(arg0 + 0x7d60);
  DestroyMemberAt20(arg0 + 0x7cc4);
  DestructWidgetList_02012908(arg0 + 0x7bc8);
  DestroyArray(arg0 + 0x78e8,2,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x7810);
  DestroyArray(arg0 + 0x6f70,6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x6e98);
  DestroyArray(arg0 + 0x6488,7,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x63b0);
  DestroyArray(arg0 + 0x56c0,9,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x55e8);
  DestroyArray(arg0 + 0x2ac8,0x1e,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908(arg0 + 0x29f0);
  DestroySoundHandle(arg0 + 0x29e8);
  DestroySoundHandle(arg0 + 0x29e0);
  DestroySoundHandle(arg0 + 0x29d8);
  DestructImageBufferC(arg0 + 0x29c4);
  DestructImageBufferC(arg0 + 0x29b0);
  DestructImageBufferC(arg0 + 0x299c);
  DestructImageBufferC(arg0 + 0x2988);
  DestructImageBufferC(arg0 + 0x2974);
  DestructImageBufferC(arg0 + 0x2960);
  DestructImageBufferC(arg0 + 0x294c);
  DestructImageBufferC(arg0 + 0x2938);
  DestructImageBufferC(arg0 + 0x2924);
  DestructImageBufferC(arg0 + 0x2910);
  DestructImageBufferC(arg0 + 0x28fc);
  DestructImageBufferC(arg0 + 0x28e8);
  DestructImageBuffer(arg0 + 0x28c0);
  DestructImageBuffer(arg0 + 0x2898);
  DestructImageBuffer(arg0 + 0x2870);
  DestructImageBuffer(arg0 + 0x2848);
  DestroyArray(arg0 + 0x25f0,0xf,0x28,DestructImageBuffer);
  DestructImageBuffer(arg0 + 0x25c8);
  DestructImageBuffer(arg0 + 0x25a0);
  DestructImageBuffer(arg0 + 0x2578);
  DestructImageBuffer(arg0 + 0x2550);
  DestructImageBuffer(arg0 + 0x2528);
  DestructImageBuffer(arg0 + 0x2500);
  ConstructResource(arg0 + 0x24f4);
  ConstructResource(arg0 + 0x24e8);
  DestructSceneControlBaseMembers(arg0,(undefined *)((u32)target_0220be54));
  OperatorDelete_02002878(arg0);
  return arg0;
}

