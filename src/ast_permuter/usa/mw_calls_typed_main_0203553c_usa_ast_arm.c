/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneControlBaseMembers main_0203553c_usa_ast
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define ConstructVirtualBaseWithVtt target_02002090
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define DestroyWidgetPanelMembers target_02043f0c
#define DestructImageBufferC target_02008c44
#define DestructTextLabel target_0204364c
#define DestroySceneWidgetResources target_02035ad4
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
extern M2C_UNK ** ConstructVirtualBaseWithVtt();
extern M2C_UNK ** DestructWidgetList_02011b80();
extern M2C_UNK ** DestructWidgetList_02012908();
extern M2C_UNK ** DestroyWidgetPanelMembers();
extern s32 DestroySoundHandle();
extern s32 DestroyMemberAt20();
extern s32 DestructWidget_02012898();
extern u8 target_020c19f8[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void * DestructTextLabel();
extern void DestroySceneWidgetResources();

undefined *DestructSceneControlBaseMembers(undefined *arg0, undefined *arg1)
{
  int iVar1;
  unsigned long new_var;
  iVar1 = (*((int *) arg0) = *((int *) arg1));
  new_var = iVar1;
  *((undefined4 *) (arg0 + (*((int *) (new_var + (-0xc)))))) = *((undefined4 *) (arg1 + 0x14));
  *((undefined4 *) (arg0 + 0x38)) = (u32) target_020c19f8;
  DestroySceneWidgetResources(arg0);
  DestructTextLabel(arg0 + 0x23e8);
  DestructImageBufferC(arg0 + 0x238c);
  DestructImageBuffer(arg0 + 0x2364);
  DestructImageBuffer(arg0 + 0x233c);
  DestroyWidgetPanelMembers(arg0 + 0xedc);
  DestroySoundHandle((int) (arg0 + 0xed4));
  DestroyMemberAt20((int) (arg0 + 0xe38));
  DestroySoundHandle((int) (arg0 + 0xe0c));
  DestroyMemberAt20((int) (arg0 + 0xd70));
  DestroySoundHandle((int) (arg0 + 0xd44));
  DestroyMemberAt20((int) (arg0 + 0xca8));
  DestructWidget_02012898((int) (arg0 + 0xb14));
  DestructWidget_02012898((int) (arg0 + 0x9a4));
  DestructWidget_02012898((int) (arg0 + 0x834));
  DestructWidget_02012898((int) (arg0 + 0x6c4));
  DestructWidget_02012898((int) (arg0 + 0x554));
  DestructWidget_02012898((int) (arg0 + 0x3e4));
  DestructWidget_02012898((int) (arg0 + 0x274));
  DestructWidgetList_02012908(arg0 + 0x19c);
  DestroySoundHandle((int) (arg0 + 0x128));
  DestroySoundHandle((int) (arg0 + 0x120));
  DestructWidgetList_02011b80(arg0 + 0x38);
  ConstructVirtualBaseWithVtt(arg0, arg1 + 8);
  return arg0;
}



