/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define DestroySoundHandle target_02005b70
#define HandleCreationNameEntryPrompt target_021e545c
#define ConstructMenuControlBaseB target_0200feb4_a1
#define ConstructFadeState target_020346c0_a1
#define ConstructListControl target_02011f90_a1
#define ConstructSceneBaseControls target_02035084_a2
#define ConstructResourceHandle target_0200138c_a1
#define ConstructSceneControlBase target_02008c18_a1
#define ConstructArrayElements target_020b5f70_a5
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
extern "C" s32 InitSoundHandle(...);
extern "C" s32 target_02005b54_a1(s32);
extern "C" s32 DestroySoundHandle(...);
extern "C" s32 ConstructMenuControlBaseB(s32);
extern "C" s32 ConstructWidgetList_02011758(...);
extern "C" s32 DestructWidget_02012898(...);
extern "C" u32 * DestructImageBuffer(...);
extern "C" u32 * ConstructFadeState(u32 *);
extern "C" u8 target_021a2b3c[];
extern "C" u8 HandleCreationNameEntryPrompt[];
extern "C" u8 target_021e55d4[];
extern "C" u8 target_021e5634[];
extern "C" u8 target_021e56a4[];
extern "C" void * ConstructListControl(void *);
extern "C" void * ConstructSceneBaseControls(void *, void *);
extern "C" void ConstructImageBuffer(...);
extern "C" void ConstructResourceHandle(u32);
extern "C" void ConstructSceneControlBase(u32);
extern "C" void ConstructArrayElements(void *, s32, s32, void *, void *);

struct Object_020b5f70 {
    void method_020b5f70(s32, s32, s32, s32);
};
struct Object_0200feb4 {
    void method_0200feb4();
};
struct Object_02005b54 {
    void method_02005b54();
};
struct Object_0200138c {
    void method_0200138c();
};
struct Object_02035084 {
    void method_02035084(s32);
};
struct Object_02008c18 {
    void method_02008c18();
};
struct Object_02011f90 {
    void method_02011f90();
};
struct Object_020346c0 {
    void method_020346c0();
};
struct MemberLayout {
    Object_02035084 member_0;
    u8 reserved_1[55];
    u32 field_38;
    u8 reserved_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    Object_02008c18 member_24d8;
    u8 reserved_24d9[19];
    Object_0200feb4 member_24ec;
    u8 reserved_24ed[215];
    Object_020b5f70 member_25c4;
    u8 reserved_25c5[2943];
    Object_0200feb4 member_3144;
    u8 reserved_3145[215];
    Object_020b5f70 member_321c;
    u8 reserved_321d[3311];
    Object_0200feb4 member_3f0c;
    u8 reserved_3f0d[215];
    Object_020b5f70 member_3fe4;
    u8 reserved_3fe5[4415];
    Object_0200feb4 member_5124;
    u8 reserved_5125[215];
    Object_020b5f70 member_51fc;
    u8 reserved_51fd[22447];
    Object_0200feb4 member_a9ac;
    u8 reserved_a9ad[215];
    Object_020b5f70 member_aa84;
    u8 reserved_aa85[735];
    Object_0200feb4 member_ad64;
    u8 reserved_ad65[215];
    Object_020b5f70 member_ae3c;
    u8 reserved_ae3d[735];
    Object_0200feb4 member_b11c;
    u8 reserved_b11d[215];
    Object_020b5f70 member_b1f4;
    u8 reserved_b1f5[367];
    Object_0200feb4 member_b364;
    u8 reserved_b365[215];
    Object_020b5f70 member_b43c;
    u8 reserved_b43d[5887];
    Object_0200feb4 member_cb3c;
    u8 reserved_cb3d[215];
    Object_020b5f70 member_cc14;
    u8 reserved_cc15[7359];
    Object_0200feb4 member_e8d4;
    u8 reserved_e8d5[215];
    Object_020b5f70 member_e9ac;
    u8 reserved_e9ad[2207];
    Object_02011f90 member_f24c;
    u8 reserved_f24d[219];
    Object_020b5f70 member_f328;
    u8 reserved_f329[31];
    Object_02005b54 member_f348;
    u8 reserved_f349[7];
    Object_02005b54 member_f350;
    u8 reserved_f351[7];
    Object_02005b54 member_f358;
    u8 reserved_f359[127];
    u32 field_f3d8;
    u8 reserved_f3dc[8100];
    u32 field_11380;
    u32 field_11384;
    u8 reserved_11388[1440];
    u32 field_11928;
    u32 field_1192c;
    u32 field_11930;
    u32 field_11934;
    u8 reserved_11938[4];
    u32 field_1193c;
    u32 field_11940;
    u8 reserved_11944[32];
    u32 field_11964;
    u8 reserved_11968[720];
    u32 field_11c38;
    u8 field_11c3c;
    u8 reserved_11c3d[3];
    u32 field_11c40;
    u8 reserved_11c44[720];
    Object_020346c0 member_11f14;
    u8 reserved_11f15[27];
    u32 field_11f30;
    u32 field_11f34;
    u32 field_11f38;
    u8 field_11f3c;
    u8 reserved_11f3d[39];
    u8 field_11f64;
    u8 reserved_11f65[75];
    u32 field_11fb0;
    u8 reserved_11fb4[4];
    Object_020b5f70 member_11fb8;
    u8 reserved_11fb9[7199];
    Object_020b5f70 member_13bd8;
    u8 reserved_13bd9[7199];
    Object_020b5f70 member_157f8;
    u8 reserved_157f9[7199];
    Object_020b5f70 member_17418;
    u8 reserved_17419[7223];
    u8 field_19050;
    u8 reserved_19051[3];
    Object_0200138c member_19054;
};
extern "C" void * ov007_021de4e0_usa_field_method_members(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  owner->member_19054.method_0200138c();
  owner->member_0.method_02035084((s32)((void *)((u32)HandleCreationNameEntryPrompt)));
  *(undefined4 *)arg0 = ((u32)target_021e55d4);
  *(undefined4 *)((int)((u8 *)arg0) + 0x19054) = ((u32)target_021e56a4);
  owner->field_38 = ((u32)target_021e5634);
  owner->member_24d8.method_02008c18();
  owner->member_24ec.method_0200feb4();
  owner->member_25c4.method_020b5f70((s32)(8), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_3144.method_0200feb4();
  owner->member_321c.method_020b5f70((s32)(9), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_3f0c.method_0200feb4();
  owner->member_3fe4.method_020b5f70((s32)(0xc), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_5124.method_0200feb4();
  owner->member_51fc.method_020b5f70((s32)(0x3d), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_a9ac.method_0200feb4();
  owner->member_aa84.method_020b5f70((s32)(2), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_ad64.method_0200feb4();
  owner->member_ae3c.method_020b5f70((s32)(2), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_b11c.method_0200feb4();
  owner->member_b1f4.method_020b5f70((s32)(1), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_b364.method_0200feb4();
  owner->member_b43c.method_020b5f70((s32)(0x10), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_cb3c.method_0200feb4();
  owner->member_cc14.method_020b5f70((s32)(0x14), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_e8d4.method_0200feb4();
  owner->member_e9ac.method_020b5f70((s32)(6), (s32)(0x170), (s32)(ConstructWidgetList_02011758), (s32)(DestructWidget_02012898));
  owner->member_f24c.method_02011f90();
  owner->member_f328.method_020b5f70((s32)(4), (s32)(8), (s32)(InitSoundHandle), (s32)(DestroySoundHandle));
  owner->member_f348.method_02005b54();
  owner->member_f350.method_02005b54();
  owner->member_f358.method_02005b54();
  owner->member_11f14.method_020346c0();
  owner->member_11fb8.method_020b5f70((s32)(0xb4), (s32)(0x28), (s32)(ConstructImageBuffer), (s32)(DestructImageBuffer));
  owner->member_13bd8.method_020b5f70((s32)(0xb4), (s32)(0x28), (s32)(ConstructImageBuffer), (s32)(DestructImageBuffer));
  owner->member_157f8.method_020b5f70((s32)(0xb4), (s32)(0x28), (s32)(ConstructImageBuffer), (s32)(DestructImageBuffer));
  owner->member_17418.method_020b5f70((s32)(0xb4), (s32)(0x28), (s32)(ConstructImageBuffer), (s32)(DestructImageBuffer));
  iVar2 = 0;
  owner->field_24c8 = 0;
  owner->field_24cc = 0;
  owner->field_24d0 = 0;
  owner->field_24d4 = 0;
  owner->field_11fb0 = 0;
  owner->field_11c3c = 0;
  owner->field_11c40 = 0;
  owner->field_11f64 = 0;
  owner->field_11f34 = 0x1000;
  owner->field_11f38 = 0;
  owner->field_11f3c = 0;
  iVar3 = 0;
  do {
    iVar4 = iVar2 * 4;
    iVar2 = iVar2 + 1;
    *(undefined4 *)((int)((u8 *)arg0) + iVar4 + 0x11f40) = 0;
  } while (iVar2 < 5);
  do {
    *(undefined4 *)((int)((u8 *)arg0) + iVar3 * 0xc + 0xf360) = 0xffffffff;
    *(undefined4 *)((int)((u8 *)arg0) + iVar3 * 0xc + 0xf364) = 0xffffffff;
    iVar2 = iVar3 + 1;
    *(undefined4 *)((int)((u8 *)arg0) + iVar3 * 0xc + 0xf368) = 0xffffffff;
    iVar3 = iVar2;
  } while (iVar2 < 10);
  iVar2 = 0;
  owner->field_f3d8 = 0;
  iVar3 = 0;
  do {
    iVar4 = 0;
    do {
      iVar1 = iVar4 * 0x2d;
      iVar4 = iVar4 + 1;
      *(undefined1 *)((int)((u8 *)arg0) + iVar1 + iVar2 * 0x32a + 0xf408) = 0;
    } while (iVar4 < 0x12);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  owner->field_11380 = 0;
  owner->field_11384 = 0;
  owner->field_11928 = 0;
  owner->field_1192c = 0;
  owner->field_11930 = 0;
  owner->field_1193c = 0;
  owner->field_11934 = owner->field_1192c;
  owner->field_11940 = 0xffffffff;
  do {
    *(int *)((int)((u8 *)arg0) + iVar3 * 4 + 0x11944) = iVar3;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 6);
  iVar3 = 0;
  do {
    iVar2 = iVar3 * 4;
    iVar3 = iVar3 + 1;
    *(undefined4 *)((int)((u8 *)arg0) + iVar2 + 0x11968) = 0;
  } while (iVar3 < 0xb4);
  owner->field_11c38 = 0;
  owner->field_11964 = 0;
  owner->field_11f30 = 0;
  owner->field_19050 = 0;
  (*(u8 *)(target_021a2b3c+0x5)) = (*(u8 *)(target_021a2b3c+0x5)) & 0x3f | 8;
  return arg0;
}

