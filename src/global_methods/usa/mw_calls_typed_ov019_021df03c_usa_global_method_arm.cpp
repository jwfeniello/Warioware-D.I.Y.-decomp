/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameEditorScene_021df03c ov019_021df03c_usa_global_method
#define DestroyArray target_020b6020_a4
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908_a1
#define DestructImageBufferC target_02008c44_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructWidgetParts_0203237c target_0203237c_a1
#define DestroySoundHandle target_02005b70_a1
#define FreeHeapLocked target_0200274c_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define ConstructResource target_0200794c_a1
#define FreeImageBufferB target_02012b0c_a1
#define DestroyEditorSubResources target_02033344_a1
#define ConstructMicrogameRuntime target_01ff9ca0_a1
#define FreeTextStringBuffer target_0200c05c_a1
#define DestructTextPanel target_02046c20_a1
#define DestructSceneControlBaseMembers target_0203553c_a2
#define DestroySceneObject target_02045da8_a1
#define FreeResourceSlot target_0200c390_a2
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
typedef signed char schar;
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
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
extern "C" s32 ConstructMicrogameRuntime(s32);
extern "C" s32 FreeHeapLocked(s32);
extern "C" s32 DestroySoundHandle(s32);
extern "C" s32 FreeTextStringBuffer(s32);
extern "C" s32 DestroyMemberAt20(s32);
extern "C" s32 DestructWidget_02012898(...);
extern "C" s32 target_02012898_a1(s32);
extern "C" s32 target_0203237c(...);
extern "C" s32 DestructWidgetParts_0203237c(s32);
extern "C" u32 * target_01ff81fc(...);
extern "C" u32 * DestructImageBuffer(u32 *);
extern "C" u32 * ConstructResource(u32 *);
extern "C" u32 * DestructImageBufferC(u32 *);
extern "C" u32 * FreeImageBufferB(u32 *);
extern "C" u32 * DestructTextPanel(u32 *);
extern "C" u8 * DestroyEditorSubResources(u8 *);
extern "C" u8 target_0220be54[];
extern "C" u8 target_0220c104[];
extern "C" u8 target_0220c164[];
extern "C" u8 target_0220c1d4[];
extern "C" void * DestructSceneControlBaseMembers(void *, void *);
extern "C" void ** DestroySceneObject(void **);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroyArray(void *, s32, s32, void *);

struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 target_021a2760;
extern "C" void * DestructMicrogameEditorScene_021df03c(void *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_0220c104);
  *(undefined4 *)((int)((u8 *)arg0) + 0x5fedc) = ((u32)target_0220c1d4);
  *(undefined4 *)((int)((u8 *)arg0) + 0x38) = ((u32)target_0220c164);
  if (*(int *)((int)((u8 *)arg0) + 0x24c8) != 0) {
    FreeHeapLocked(*(int *)((int)((u8 *)arg0) + 0x24c8));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24c8) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24cc) != 0) {
    FreeHeapLocked(*(int *)((int)((u8 *)arg0) + 0x24cc));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24cc) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24d0) != 0) {
    FreeHeapLocked(*(int *)((int)((u8 *)arg0) + 0x24d0));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24d0) = 0;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x24d4) != 0) {
    FreeHeapLocked(*(int *)((int)((u8 *)arg0) + 0x24d4));
    *(undefined4 *)((int)((u8 *)arg0) + 0x24d4) = 0;
  }
  target_021a2760.method_0200c390((s32)(0x14));
  target_021a2760.method_0200c390((s32)(0x15));
  FreeTextStringBuffer((int)((u8 *)arg0) + 0x5fe90);
  DestroyEditorSubResources((uchar *)((int)((u8 *)arg0) + 0x5ed08));
  DestroyEditorSubResources((uchar *)((int)((u8 *)arg0) + 0x5db80));
  ConstructMicrogameRuntime((int)((u8 *)arg0) + 0x2b99c);
  FreeImageBufferB((uint *)((int)((u8 *)arg0) + 0x2b8f8));
  FreeImageBufferB((uint *)((int)((u8 *)arg0) + 0x2b878));
  DestructTextPanel((uint *)((int)((u8 *)arg0) + 0x2b424));
  target_02012898_a1((int)((u8 *)arg0) + 0x2b2b4);
  DestroySoundHandle((int)((u8 *)arg0) + 0x2b298);
  DestroyMemberAt20((int)((u8 *)arg0) + 0x2b1fc);
  DestroySceneObject((void **)((int)((u8 *)arg0) + 0x2ade8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x27468),0x28,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x27390));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x25e00),0xf,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x24870),0xf,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x232e0),0xf,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x23000),2,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x22f28));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x22db8),1,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x21828),0xf,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x21750));
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x21678));
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x215a0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x212c0),2,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x20a20),6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x20948));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1f978),0xb,0x170,DestructWidget_02012898);
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0x1f860);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1f788));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1f618),1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1f540));
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0x1f428);
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0x1f310);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1eec0),3,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1ede8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1e6b8),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1e5e0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1deb0),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1ddd8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1d538),6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1d460));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1cd30),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1cc58));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1c528),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1c450));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x1b5f0),10,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x1b518));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x185a8),0x21,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x18148),4,0x118,target_0203237c);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x18070));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x17940),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x17868));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x16898),0xb,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x167c0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x15510),0xd,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x15438));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x148b8),8,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x147e0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x12840),0x16,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x12768));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x11d58),7,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x11c80));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x11b10),1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x11a38));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x118c8),1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x117f0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x110c0),5,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x10fe8));
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0x10ed0);
  DestroyArray((void *)((int)((u8 *)arg0) + 0xff00),0xb,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xfe28));
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0xfd10);
  DestroyArray((void *)((int)((u8 *)arg0) + 0xf8c0),3,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xf7e8));
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0xf6d0);
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0xf5b8);
  DestroyArray((void *)((int)((u8 *)arg0) + 0xf448),1,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xf370));
  DestroyArray((void *)((int)((u8 *)arg0) + 0xedb0),4,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xecd8));
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xec00));
  DestructWidgetParts_0203237c((int)((u8 *)arg0) + 0xeae8);
  DestroyArray((void *)((int)((u8 *)arg0) + 0xd9a8),0xc,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xd8d0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0xaad0),0x20,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0xa9f8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x9468),0xf,0x170,DestructWidget_02012898);
  DestroyArray((void *)((int)((u8 *)arg0) + 0x7ed8),0xf,0x170,DestructWidget_02012898);
  target_02012898_a1((int)((u8 *)arg0) + 0x7d68);
  DestroySoundHandle((int)((u8 *)arg0) + 0x7d60);
  DestroyMemberAt20((int)((u8 *)arg0) + 0x7cc4);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x7bc8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x78e8),2,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x7810));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x6f70),6,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x6e98));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x6488),7,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x63b0));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x56c0),9,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x55e8));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x2ac8),0x1e,0x170,DestructWidget_02012898);
  DestructWidgetList_02012908((int **)((int)((u8 *)arg0) + 0x29f0));
  DestroySoundHandle((int)((u8 *)arg0) + 0x29e8);
  DestroySoundHandle((int)((u8 *)arg0) + 0x29e0);
  DestroySoundHandle((int)((u8 *)arg0) + 0x29d8);
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x29c4));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x29b0));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x299c));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2988));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2974));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2960));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x294c));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2938));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2924));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x2910));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x28fc));
  DestructImageBufferC((uint *)((int)((u8 *)arg0) + 0x28e8));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x28c0));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2898));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2870));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2848));
  DestroyArray((void *)((int)((u8 *)arg0) + 0x25f0),0xf,0x28,target_01ff81fc);
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x25c8));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x25a0));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2578));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2550));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2528));
  DestructImageBuffer((uint *)((int)((u8 *)arg0) + 0x2500));
  ConstructResource((uint *)((int)((u8 *)arg0) + 0x24f4));
  ConstructResource((uint *)((int)((u8 *)arg0) + 0x24e8));
  DestructSceneControlBaseMembers(arg0,(void *)((u32)target_0220be54));
  return arg0;
}

