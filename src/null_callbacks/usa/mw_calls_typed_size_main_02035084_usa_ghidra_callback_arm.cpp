/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneBaseControls main_02035084_usa_ghidra_callback
#define ConstructWidgetList_02011758 target_02011758_a1
#define ConstructWidget_0200dcd0 target_0200dcd0_a1
#define InitSoundHandle target_02005b54_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define ConstructMenuControlBase target_0200fe84_a1
#define ConstructMenuControlBaseB target_0200feb4_a1
#define InitMessageWindow target_020435b8_a1
#define ConstructPanel target_02043d54_a1
#define ConstructSceneControlBase target_02008c18_a1
#define InitAudioStreamFields target_02016fac_a1
#define ConstructStreamBaseVirtual target_02028464_a2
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
#define true 1
#define false 0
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
struct Data_ConstructImageBuffer_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_InitSoundHandle_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_ConstructSceneControlBase_arg0 {
    u32 field_0;
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u8 field_10;
};
struct Data_ConstructWidget_0200dcd0_arg0_field0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ConstructMenuControlBaseB_arg0 {
    u32 field_0;
    u8 padding_4[208];
    u8 field_d4;
};
struct Data_ConstructWidgetList_02011758_arg0 {
    u32 field_0;
    u8 padding_4[184];
    u8 field_bc;
    u8 padding_bd[175];
    u16 field_16c;
    u16 field_16e;
};
struct Data_InitAudioStreamFields_arg0 {
    u32 field_0;
    u8 padding_4[44];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u8 field_50;
    u8 field_51;
};
struct Data_ConstructStreamBaseVirtual_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_ConstructStreamBaseVirtual_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_ConstructSceneBaseControls_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[16];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u8 padding_158[8];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u8 padding_190[4];
    u16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[8519];
    u32 field_22e0;
    u8 padding_22e4[84];
    u32 field_2338;
    u8 padding_233c[140];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
    u8 field_23e6;
    u8 padding_23e7[217];
    u32 field_24c0;
    u8 field_24c4;
    u8 field_24c5;
};
struct Data_ConstructSceneBaseControls_arg1 {
    u32 field_0;
    u8 padding_4[16];
    u32 field_14;
};
struct Data_InitMessageWindow_arg0 {
    u8 padding_0[176];
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
    u32 field_bc;
    u32 field_c0;
    u8 field_c4;
    u8 field_c5;
    u8 field_c6;
    u8 padding_c7[1];
    u16 field_c8;
    u16 field_ca;
    u8 field_cc;
    u8 field_cd;
};
struct Data_ConstructPanel_arg0 {
    u32 field_0;
    u8 padding_4[412];
    u32 field_1a0;
    u32 field_1a4;
    u8 padding_1a8[4544];
    u16 field_1368;
    u8 padding_136a[114];
    u32 field_13dc;
    u32 field_13e0;
    u32 field_13e4;
    u32 field_13e8;
    u32 field_13ec;
    u8 field_13f0;
    u8 field_13f1;
    u8 field_13f2;
    u8 field_13f3;
    u8 field_13f4;
    u8 field_13f5;
    u8 padding_13f6[2];
    u8 field_13f8;
    u8 padding_13f9[1];
    u16 field_13fa;
    u16 field_13fc;
    u16 field_13fe;
    u8 field_1400;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK ** ConstructWidget_0200dcd0(struct Data_ConstructWidget_0200dcd0_arg0_field0 **);
extern "C" s32 ConstructMenuControlBase(s32);
extern "C" u8 target_020c19f8[];
extern "C" void * InitSoundHandle(struct Data_InitSoundHandle_arg0 *);
extern "C" void * ConstructMenuControlBaseB(struct Data_ConstructMenuControlBaseB_arg0 *);
extern "C" void * ConstructWidgetList_02011758(struct Data_ConstructWidgetList_02011758_arg0 *);
extern "C" void * InitMessageWindow(struct Data_InitMessageWindow_arg0 *);
extern "C" void * ConstructPanel(struct Data_ConstructPanel_arg0 *);
extern "C" void ConstructImageBuffer(struct Data_ConstructImageBuffer_arg0 *);
extern "C" void ConstructSceneControlBase(struct Data_ConstructSceneControlBase_arg0 *);
extern "C" void InitAudioStreamFields(struct Data_InitAudioStreamFields_arg0 *);
extern "C" void ConstructStreamBaseVirtual(struct Data_ConstructStreamBaseVirtual_arg0 *, struct Data_ConstructStreamBaseVirtual_arg1 *);

extern "C" void * ConstructSceneBaseControls(struct Data_ConstructSceneBaseControls_arg0 *arg0,struct Data_ConstructSceneBaseControls_arg1 *arg1)

{
  uint uVar1;
  struct Data_ConstructSceneBaseControls_arg0 *pDVar2;
  
  ConstructStreamBaseVirtual((struct Data_ConstructStreamBaseVirtual_arg0 *)arg0,(struct Data_ConstructStreamBaseVirtual_arg1 *)arg1->padding_4);
  ConstructMenuControlBase((int)&arg0->field_38);
  uVar1 = arg1->field_0;
  arg0->field_0 = uVar1;
  *(uint *)(arg0->padding_4 + *(int *)(uVar1 - 0xc) + -4) = arg1->field_14;
  arg0->field_38 = ((u32)target_020c19f8);
  InitSoundHandle((struct Data_InitSoundHandle_arg0 *)arg0->padding_120);
  InitSoundHandle((struct Data_InitSoundHandle_arg0 *)(arg0->padding_120 + 8));
  ConstructMenuControlBaseB((struct Data_ConstructMenuControlBaseB_arg0 *)(arg0->padding_199 + 3));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0xdb));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x24b));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x3bb));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x52b));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x69b));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x80b));
  ConstructWidgetList_02011758((struct Data_ConstructWidgetList_02011758_arg0 *)(arg0->padding_199 + 0x97b));
  ConstructWidget_0200dcd0((struct Data_ConstructWidget_0200dcd0_arg0_field0 **)(arg0->padding_199 + 0xaeb));
  ConstructWidget_0200dcd0((struct Data_ConstructWidget_0200dcd0_arg0_field0 **)(arg0->padding_199 + 0xbb3));
  ConstructWidget_0200dcd0((struct Data_ConstructWidget_0200dcd0_arg0_field0 **)(arg0->padding_199 + 0xc7b));
  ConstructPanel((struct Data_ConstructPanel_arg0 *)(arg0->padding_199 + 0xd43));
  InitAudioStreamFields((struct Data_InitAudioStreamFields_arg0 *)arg0->padding_22e4);
  ConstructImageBuffer((struct Data_ConstructImageBuffer_arg0 *)arg0->padding_233c);
  ConstructImageBuffer((struct Data_ConstructImageBuffer_arg0 *)(arg0->padding_233c + 0x28));
  ConstructSceneControlBase((struct Data_ConstructSceneControlBase_arg0 *)(arg0->padding_233c + 0x50));
  InitMessageWindow((struct Data_InitMessageWindow_arg0 *)(arg0->padding_23e7 + 1));
  arg0->field_110 = 0;
  arg0->field_114 = 0;
  arg0->field_118 = 0;
  arg0->field_11c = 0;
  arg0->field_130 = 0;
  arg0->field_132 = 0;
  arg0->field_134 = 0;
  arg0->field_136 = 0;
  arg0->field_138 = 0;
  arg0->field_13a = 0;
  arg0->field_13c = 0;
  arg0->field_13e = 0;
  arg0->field_140 = 0;
  arg0->field_144 = 0;
  arg0->field_148 = 0;
  arg0->field_14c = 0;
  arg0->field_150 = 0;
  pDVar2 = arg0;
  if (arg0 != (struct Data_ConstructSceneBaseControls_arg0 *)0x0) {
    pDVar2 = (struct Data_ConstructSceneBaseControls_arg0 *)&arg0->field_38;
  }
  arg0->field_154 = (uint)pDVar2;
  *reinterpret_cast<Callback *>(&(arg0->field_160)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_168)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_170)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_178)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_180)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_188)) = 0;
  arg0->field_196 = 0xc;
  arg0->field_194 = 0xb;
  arg0->field_198 = '\x01';
  arg0->field_22e0 = 0;
  arg0->field_2338 = 0;
  arg0->field_23c8 = 0;
  arg0->field_23cc = 0;
  arg0->field_23d0 = 0;
  arg0->field_23d4 = 0;
  arg0->field_23d8 = 0;
  arg0->field_23dc = 2;
  arg0->field_23e0 = 2;
  arg0->field_23e4 = '\x0e';
  arg0->field_23e5 = '\x01';
  arg0->field_23e6 = '\x01';
  arg0->field_24c0 = 0;
  arg0->field_24c4 = '\0';
  arg0->field_24c5 = '\0';
  return arg0;
}

