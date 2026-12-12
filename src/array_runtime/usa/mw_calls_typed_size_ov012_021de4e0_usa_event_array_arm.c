/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCreationModeScene ov012_021de4e0_usa_event_array
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructImageBuffer target_01ff81c4
#define ConstructSceneControlBase target_02008c18
#define InitSoundHandle target_02005b54
#define DestructImageBufferC target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define ConstructDerivedObject target_02011b58
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_020129c0 target_020129c0
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructResourceHandle target_0200138c
#define InitWidgetArray target_0201683c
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
typedef M2C_UNK ArrayElement();
struct MenuStateSlots { unsigned char prefix[0x1e804]; unsigned slots[4]; };
extern ArrayElement ConstructImageBuffer;
extern ArrayElement DestructImageBuffer;
extern ArrayElement InitSoundHandle;
extern ArrayElement DestroySoundHandle;
extern ArrayElement ConstructSceneControlBase;
extern ArrayElement DestructImageBufferC;
extern ArrayElement ConstructMenuControlBaseB;
extern ArrayElement ConstructWidgetList_02011758;
extern ArrayElement ConstructDerivedObject;
extern ArrayElement DestructWidget_02012898;
extern ArrayElement DestructWidgetList_02012908;
extern ArrayElement DestructWidget_020129c0;
extern u8 target_021ed184[];
extern u8 target_021ed6e0[];
extern u8 target_021ed740[];
extern u8 target_021ed7b0[];
extern void * InitCallbackWidget();
extern void * ConstructListControl();
extern void * ConstructFadeState();
extern void * ConstructSceneBaseControls();
extern void * ConstructPromptSprite();
extern void * ConstructSceneMenuControls();
extern void * ConstructSceneTextWidget();
extern void * InitPromptSprite();
extern void ConstructResourceHandle();
extern void InitWidgetArray();
extern void ConstructArrayElements(void *, unsigned, unsigned, ArrayElement *, ArrayElement *);

undefined * ConstructCreationModeScene(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  ConstructResourceHandle(arg0 + 0x29eac);
  ConstructSceneBaseControls(arg0,(undefined *)((u32)target_021ed184));
  *(undefined4 *)arg0 = ((u32)target_021ed6e0);
  *(undefined4 *)(arg0 + 0x29eac) = ((u32)target_021ed7b0);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021ed740);
  ConstructArrayElements(arg0 + 0x24d8,4,0x28,ConstructImageBuffer,DestructImageBuffer);
  ConstructImageBuffer(arg0 + 0x2578);
  ConstructImageBuffer(arg0 + 0x25a0);
  ConstructImageBuffer(arg0 + 0x25c8);
  ConstructImageBuffer(arg0 + 0x25f0);
  ConstructImageBuffer(arg0 + 0x2618);
  ConstructImageBuffer(arg0 + 0x2640);
  ConstructImageBuffer(arg0 + 0x2668);
  ConstructImageBuffer(arg0 + 0x2690);
  ConstructImageBuffer(arg0 + 0x26b8);
  ConstructImageBuffer(arg0 + 0x26e0);
  ConstructImageBuffer(arg0 + 0x2708);
  ConstructSceneControlBase(arg0 + 0x2730);
  ConstructSceneControlBase(arg0 + 0x2744);
  ConstructSceneControlBase(arg0 + 0x2758);
  ConstructSceneControlBase(arg0 + 0x276c);
  ConstructArrayElements(arg0 + 0x2780,4,0x14,ConstructSceneControlBase,DestructImageBufferC);
  ConstructSceneControlBase(arg0 + 0x27d0);
  ConstructSceneControlBase(arg0 + 0x27e4);
  ConstructSceneControlBase(arg0 + 0x27f8);
  ConstructSceneControlBase(arg0 + 0x280c);
  ConstructSceneControlBase(arg0 + 0x2820);
  ConstructArrayElements(arg0 + 0x2834,2,0x14,ConstructSceneControlBase,DestructImageBufferC);
  InitSoundHandle(arg0 + 0x285c);
  InitSoundHandle(arg0 + 0x2864);
  ConstructArrayElements(arg0 + 0x286c,4,8,InitSoundHandle,DestroySoundHandle);
  InitSoundHandle(arg0 + 0x288c);
  InitCallbackWidget(arg0 + 0x2894);
  ConstructArrayElements(arg0 + 0x297c,4,0x174,ConstructDerivedObject,DestructWidget_020129c0);
  ConstructMenuControlBaseB(arg0 + 0x2f4c);
  ConstructArrayElements(arg0 + 0x3024,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x35e4);
  ConstructArrayElements(arg0 + 0x36bc,2,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x399c);
  ConstructArrayElements(arg0 + 0x3a74,2,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x3d54);
  ConstructArrayElements(arg0 + 0x3e2c,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x43ec);
  ConstructArrayElements(arg0 + 0x44c4,2,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x47a4);
  ConstructArrayElements(arg0 + 0x487c,0x13,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x63cc);
  ConstructArrayElements(arg0 + 0x64a4,0x1e,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x8fc4);
  ConstructArrayElements(arg0 + 0x909c,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x965c);
  ConstructArrayElements(arg0 + 0x9734,1,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x98a4);
  ConstructMenuControlBaseB(arg0 + 0x997c);
  ConstructArrayElements(arg0 + 0x9a54,0x23,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0xcca4);
  ConstructArrayElements(arg0 + 0xcd7c,2,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0xd05c);
  ConstructArrayElements(arg0 + 0xd134,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0xd6f4);
  ConstructArrayElements(arg0 + 0xd7cc,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0xdd8c);
  ConstructArrayElements(arg0 + 0xde64,4,0xd8,ConstructMenuControlBaseB,DestructWidgetList_02012908);
  ConstructArrayElements(arg0 + 0xe1c4,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructArrayElements(arg0 + 0xe784,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructArrayElements(arg0 + 0xed44,4,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructArrayElements(arg0 + 0xf304,0x10,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x10a04);
  ConstructMenuControlBaseB(arg0 + 0x10adc);
  ConstructArrayElements(arg0 + 0x10bb4,6,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x11454);
  ConstructArrayElements(arg0 + 0x1152c,0x32,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x15d0c);
  ConstructArrayElements(arg0 + 0x15de4,9,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x16ad4);
  ConstructArrayElements(arg0 + 0x16bac,9,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x1789c);
  ConstructArrayElements(arg0 + 0x17974,3,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x17dc4);
  ConstructArrayElements(arg0 + 0x17e9c,3,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x182ec);
  ConstructArrayElements(arg0 + 0x183c4,6,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x18c64);
  ConstructArrayElements(arg0 + 0x18d3c,0x13,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructMenuControlBaseB(arg0 + 0x1a88c);
  ConstructArrayElements(arg0 + 0x1a964,0x23,0x170,ConstructWidgetList_02011758,DestructWidget_02012898);
  ConstructWidgetList_02011758(arg0 + 0x1dbb4);
  ConstructPromptSprite(arg0 + 0x1dd24);
  ConstructWidgetList_02011758(arg0 + 0x1deb4);
  ConstructSceneTextWidget(arg0 + 0x1e024);
  ConstructListControl(arg0 + 0x1e414);
  InitPromptSprite(arg0 + 0x1e4f0);
  InitWidgetArray(arg0 + 0x1e82c);
  ConstructFadeState(arg0 + 0x1e838);
  ConstructSceneMenuControls(arg0 + 0x1e854);
  iVar1 = 0;
  *(undefined4 *)(arg0 + 0x24c8) = 0;
  *(undefined4 *)(arg0 + 0x24cc) = 0;
  *(undefined4 *)(arg0 + 0x24d0) = 0;
  *(undefined4 *)(arg0 + 0x24d4) = 0;
  *(undefined4 *)(arg0 + 0x1e7fc) = 0;
  *(undefined4 *)(arg0 + 0x1e800) = 0xffffffff;
  *(undefined4 *)(arg0 + 0x1e814) = 1;
  for (; iVar1 != 4; ++iVar1) {
    *((unsigned *)(arg0 + iVar1 * 4) + 0x7a01) = 0;
  }
  arg0[0x1e818] = 0;
  *(undefined4 *)(arg0 + 0x1e81c) = 0;
  *(undefined4 *)(arg0 + 0x1e820) = 0;
  *(undefined4 *)(arg0 + 0x1e824) = 0;
  iVar1 = 0;
  do {
    arg0[iVar1 + 0x1e828] = 1;
    ++iVar1;
  } while (iVar1 < 4);
  *(undefined4 *)(arg0 + 0x29ea0) = 0;
  return arg0;
}

