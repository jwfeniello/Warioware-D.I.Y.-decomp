/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotion target_0200d78c
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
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
struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" s32 RandomRangeInclusive_01ff80b4(...);
extern "C" s32 StartWidgetMotionDefault(...);
extern "C" s32 StartWidgetMotion(...);
extern "C" s32 SetControlVisibility(...);
extern "C" u8 target_01ffe200[];
extern "C" u8 target_0220a1bc[];
extern "C" u8 target_0220b5e0[];
extern "C" void UpdateAnimationTimer(...);

extern "C" void ov019_021f9724_usa_cppvirtual(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  
  iVar1 = *(int *)(param_1 + 0x2b730);
  if (iVar1 == 0x1f) {
    *(undefined4 *)(param_1 + 0x2b75c) = *(undefined4 *)(param_1 + 0x2b80c);
  }
  else if (iVar1 == 0x25) {
    *(int *)(param_1 + 0x2b75c) = *(int *)(param_1 + 0x2b810) + 6;
  }
  else if (iVar1 == 0x31) {
    *(int *)(param_1 + 0x2b75c) = *(int *)(param_1 + 0x2b80c) + 9;
  }
  switch(*(undefined4 *)(param_1 + 0x2b75c)) {
  case 0:
    goto code_r0x021f97bc;
  case 1:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,-0x78,0,'\x01');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x3c,-1,-0x78,0,'\x01');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xb4,-1,0,0,'\0');
    SetControlVisibility(param_1 + 0x110c0,0);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotion((void *)(param_1 + 0x110e4),0,-1,0,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11680,0);
    SetControlVisibility(param_1 + 0x11510,0);
    SetControlVisibility(param_1 + 0x11230,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11254));
    StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11254),0xb4,0xa7,0,0,'\0','\x01');
    break;
  case 2:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,-0x78,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,-0x38,0,'\0');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x8c,-1,0x38,0,'\0');
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,0x95,0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0x38,0,'\x04');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x9a,-0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,-0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,-0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11510,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11534));
    StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9d,0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11230,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11254));
    StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,0xa8,-0x38,0,'\0','\x01');
    break;
  case 3:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,-0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,-0x38,0,'\0');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xaa,-1,0x38,0,'\0');
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,0x94,0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0x38,0,'\0');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0xaa,-1,-0x38,0,'\0');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x9a,-0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,-0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,-0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11510,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11534));
    StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9b,0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11230,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11254));
    StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,0xa9,0,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11254),200,0xa9,0,0,'\0','\0');
    break;
  case 4:
    goto code_r0x021fa5ec;
  case 5:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,-0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,-0x38,0,'\0');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x9b,-1,-0x38,0,'\x01');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xff,-1,0x2c,0,'\0');
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,0x94,0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0x38,0,'\x04');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x9a,-0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,-0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,-0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11510,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11534));
    StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9b,0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11230,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11254));
    StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,0xa0,0,0,'\0','\x01');
    break;
  case 6:
    goto code_r0x021f97bc;
  case 7:
code_r0x021f97bc:
    iVar1 = RandomRangeInclusive_01ff80b4((int *)&(*(u32 *)target_01ffe200),0,2);
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,0,-0x60,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,0,0,'\x04');
    iVar2 = *(int *)(param_1 + 0x2b75c);
    if (iVar2 == 0) {
      StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xe6,-1,0,0,'\x01');
      StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x166,-1,0x80,0,'\0');
    }
    else if (iVar2 == 6) {
      StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xe6,-1,0,0,'\x01');
      StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x16e,-1,0x60,-0x60,'\0');
    }
    else if (iVar2 == 7) {
      if (iVar1 == 0) {
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xf0,-1,0,0,'\x01');
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x170,-1,0x80,0,'\0');
      }
      else if (iVar1 == 1) {
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xf0,-1,0,0,'\x01');
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x150,-1,0,-0x60,'\0');
      }
      else if (iVar1 == 2) {
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xf0,-1,0,0,'\x01');
        StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x178,-1,-0x60,-0x60,'\0');
      }
    }
    if (*(int *)(param_1 + 0x2b75c) == 0) {
      sVar3 = 0x95;
    }
    else {
      sVar3 = 0x98;
    }
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,sVar3,-0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0,0,'\x04');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x99,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,0,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,0,0,'\0','\0');
    if (*(int *)(param_1 + 0x2b75c) == 0) {
      SetControlVisibility(param_1 + 0x11510,1);
      UpdateAnimationTimer((void *)(param_1 + 0x11534));
      StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9c,0,0,'\0','\0');
      StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,0,0,'\0','\x01');
      StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,0,0,'\0','\0');
    }
    else {
      SetControlVisibility(param_1 + 0x11510,0);
    }
    SetControlVisibility(param_1 + 0x11230,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11254));
    switch(*(undefined4 *)(param_1 + 0x2b75c)) {
    case 0:
      StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
      StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,0xa3,0,0,'\0','\x01');
      break;
    case 1:
      break;
    case 2:
      break;
    case 3:
      break;
    case 4:
      break;
    case 5:
      break;
    case 6:
      StartWidgetMotion((void *)(param_1 + 0x11254),0,0xa1,0,0,'\0','\0');
      StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,0xa2,0,0,'\0','\x01');
      break;
    case 7:
      StartWidgetMotion((void *)(param_1 + 0x11254),0,-1,0,0,'\0','\0');
      StartWidgetMotion((void *)(param_1 + 0x11254),0x8c,
                    (short)((uint)((iVar1 + 0xa4) * 0x10000) >> 0x10),0,0,'\0','\x01');
      break;
    case 8:
      SetControlVisibility(param_1 + 0x11230,0);
    }
    break;
  case 8:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,-0x78,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,-0x38,0,'\0');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x8c,-1,-0x38,0,'\x01');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0xfc,-1,0x38,0,'\0');
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,0x95,0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0x38,0,'\x04');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x9a,-0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,-0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,-0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11510,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11534));
    StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9f,0x38,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,0x38,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,0x38,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11230,0);
    break;
  case 9:
    goto code_r0x021fa5ec;
  case 10:
    goto code_r0x021fa5ec;
  case 0xb:
    goto code_r0x021fa5ec;
  case 0xc:
code_r0x021fa5ec:
    SetControlVisibility(param_1 + 0x113a0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x113c4));
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0,-1,0,-0x60,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x113c4),0x1e,-1,0,0,'\0');
    iVar1 = 0;
    do {
      if (*(int *)(param_1 + 0x2b75c) == 4) {
        iVar2 = 1;
      }
      else {
        iVar2 = *(int *)(param_1 + 0x2b75c) + -9;
      }
      StartWidgetMotionDefault((void *)(param_1 + 0x113c4),(short)iVar1 + 0x78,-1,
                    (short)(char)(&(*(u8 *)target_0220a1bc))[iVar1 * 2 + iVar2 * 0x168],
                    (char)(&(*(u8 *)target_0220a1bc))[iVar1 * 2 + iVar2 * 0x168 + 1] + 1,'\0');
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0xb4);
    SetControlVisibility(param_1 + 0x110c0,1);
    UpdateAnimationTimer((void *)(param_1 + 0x110e4));
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0,0x97,-0x80,0,'\x04');
    StartWidgetMotionDefault((void *)(param_1 + 0x110e4),0x1e,-1,0,0,'\x04');
    SetControlVisibility(param_1 + 0x11680,1);
    UpdateAnimationTimer((void *)(param_1 + 0x116a4));
    StartWidgetMotion((void *)(param_1 + 0x116a4),0,0x99,0,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x1e,-1,0,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x116a4),0x6e,-1,0,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11510,1);
    UpdateAnimationTimer((void *)(param_1 + 0x11534));
    StartWidgetMotion((void *)(param_1 + 0x11534),0,0x9e,8,0,'\0','\0');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x1e,-1,8,0,'\0','\x01');
    StartWidgetMotion((void *)(param_1 + 0x11534),0x6e,-1,8,0,'\0','\0');
    SetControlVisibility(param_1 + 0x11230,0);
  }
  *(undefined4 *)(param_1 + 0x10ff4) = 0;
  iVar1 = (*(s32 *)(target_0220b5e0+0x254)) + -0x70;
  *(undefined4 *)(param_1 + 0x11044) = (*(u32 *)(target_0220b5e0+0x250));
  *(int *)(param_1 + 0x11048) = iVar1;
  ((DispatchSlot3 *)((param_1 + 0x10fe8)))->method_3((int *)(param_1 + 0x10fe8), 0x1000);
  return;
}

