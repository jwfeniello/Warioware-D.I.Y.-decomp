/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyClampedBufferRange target_01ff8488
#define CountPackedEntries target_0202de9c
#define WriteRuleBits target_0202d610
#define DrawRuleParameterText target_021f668c
#define FreeTextStringBuffer target_0200c05c
#define IsEditorModeAvailable target_02206698
#define SetRect_0203734c target_0203734c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define InitTextStringBuffer target_0200c034
#define DrawTextDefaultFont target_0208b098
#define SetControlVisibility target_0200ea20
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
extern "C" s32 FreeTextStringBuffer(...);
extern "C" s32 CountPackedEntries(...);
extern "C" s32 DrawRuleParameterText(...);
extern "C" s32 IsEditorModeAvailable(...);
extern "C" u32 * SetRect_0203734c(...);
extern "C" u8 target_021a0a50[];
extern "C" u8 target_021cad24[];
extern "C" void InitCanvasSurface(...);
extern "C" void FillBufferRange(...);
extern "C" void CopyClampedBufferRange(...);
extern "C" void InitTextStringBuffer(...);
extern "C" void SetControlVisibility(...);
extern "C" void WriteRuleBits(...);
extern "C" void DrawTextDefaultFont(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[9476];
    s32 field_2504;
    u8 reserved_2508[116];
    s32 field_257c;
    u8 reserved_2580[62122];
    s16 field_1182a;
    u8 reserved_1182c[156];
    Object_0200ea20 member_118c8;
    u8 reserved_118c9[425];
    s16 field_11a72;
    u8 reserved_11a74[156];
    Object_0200ea20 member_11b10;
    u8 reserved_11b11[105503];
    u32 field_2b730;
    u8 reserved_2b734[56];
    s32 field_2b76c;
    u8 reserved_2b770[120];
    s32 field_2b7e8;
    u8 reserved_2b7ec[108];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
    s32 field_2b864;
    s32 field_2b868;
};
extern "C" void ov019_021f33e4_usa_field_method_members_raw(void *arg0,int arg1,int arg2,int arg3)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uchar *puVar6;
  uchar *puVar7;
  uint arg2_00;
  int *piVar8;
  int iVar9;
  int iStack_b8;
  int iStack_b0;
  uchar auStack_a4 [8];
  uint auStack_9c [4];
  undefined1 auStack_8c [24];
  undefined1 auStack_74 [76];
  int iStack_28;
  
  iVar4 = 6;
  puVar6 = (uchar *)((int)((u8 *)arg0) + 0x2b848);
  puVar7 = auStack_a4;
  iStack_28 = arg3;
  do {
    iVar4 = iVar4 + -1;
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  } while (iVar4 != 0);
  owner->member_118c8.method_0200ea20((s32)(0));
  owner->member_11b10.method_0200ea20((s32)(0));
  switch(owner->field_2b730) {
  case 0x40:
    goto code_r0x021f3468;
  case 0x41:
code_r0x021f3468:
    iVar4 = 6;
    puVar6 = auStack_a4;
    puVar7 = (uchar *)(owner->field_2b76c * 6 + (*(s32 *)(target_021cad24+0xb2c)) + 0xe5b9);
    do {
      iVar4 = iVar4 + -1;
      *puVar6 = *puVar7;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    } while (iVar4 != 0);
    break;
  case 0x42:
    WriteRuleBits((int)(auStack_a4 + owner->field_2b7e8),0,4,3);
    WriteRuleBits((int)(auStack_a4 + owner->field_2b7e8),4,4,0xf);
    break;
  case 0x43:
    WriteRuleBits((int)(auStack_a4 + owner->field_2b7e8),0,4,3);
  }
  if (arg3 != 0) {
    iVar4 = 0;
    do {
      iVar1 = iVar4 * 0x170;
      iVar4 = iVar4 + 1;
      *(byte *)((int)((u8 *)arg0) + iVar1 + 0x15530) = *(byte *)((int)((u8 *)arg0) + iVar1 + 0x15530) | 0x80;
    } while (iVar4 < 6);
    iVar4 = 0;
    do {
      iVar1 = (iVar4 + 6) * 0x170;
      iVar4 = iVar4 + 1;
      *(byte *)((int)((u8 *)arg0) + iVar1 + 0x15530) = *(byte *)((int)((u8 *)arg0) + iVar1 + 0x15530) | 0x80;
    } while (iVar4 < 6);
  }
  owner->field_2b858 = 0;
  owner->field_2b85c = 0;
  owner->field_2b860 = 0;
  owner->field_2b864 = arg1;
  owner->field_2b868 = arg2;
  owner->field_1182a = (short)owner->field_2b858 * -8;
  owner->field_11a72 = (short)owner->field_2b858 * -8;
  iVar4 = CountPackedEntries((int)auStack_a4);
  arg2_00 = iVar4 * 3 + 4;
  if ((arg3 != 0) && (iVar1 = CountPackedEntries((int)auStack_a4), iVar1 < 6)) {
    arg2_00 = iVar4 * 3 + 8;
  }
  uVar2 = owner->field_2b864 + owner->field_2b868;
  if ((int)arg2_00 < (int)uVar2) {
    arg2_00 = uVar2;
  }
  InitCanvasSurface((void *)((int)((u8 *)arg0) + 0x2578),0x1c,arg2_00);
  FillBufferRange((void *)((int)((u8 *)arg0) + 0x2578),0);
  InitTextStringBuffer(auStack_74);
  DrawTextDefaultFont((int)auStack_8c,owner->field_257c,0x1c,arg2_00,4);
  SetRect_0203734c(auStack_9c,(int)auStack_8c,((u32)target_021a0a50),0,6);
  iVar1 = *(int *)((int)((u8 *)arg0) + 0x2b860);
  *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar1 + 1;
  CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar1 * 0x380,owner->field_2504,0,0x380);
  iVar1 = *(int *)((int)((u8 *)arg0) + 0x2b860);
  *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar1 + 1;
  CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar1 * 0x380,owner->field_2504,0x9c00,0x380
               );
  iStack_b0 = 0x40;
  iVar1 = (int)((u8 *)arg0) + 0x15510;
  piVar8 = (int *)((int)((u8 *)arg0) + 0x2b860);
  iVar9 = 0;
  do {
    iVar5 = *(int *)((int)((u8 *)arg0) + 0x2b860);
    iVar3 = DrawRuleParameterText(arg0,0,auStack_a4 + iVar9,(int *)0x0,0,0,'\0',(int *)0x0,(int *)0x0)
    ;
    if (1 < iVar3) {
      iVar3 = *(int *)((int)((u8 *)arg0) + 0x2b860);
      *piVar8 = *piVar8 + 1;
      CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar3 * 0x380,owner->field_2504,0xa000,
                    0x380);
      if (iVar9 == iVar4 + -1) {
        iVar3 = *(int *)((int)((u8 *)arg0) + 0x2b860);
        *piVar8 = *piVar8 + 1;
        CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar3 * 0x380,owner->field_2504,0x5c00
                      ,0x380);
        iVar3 = *(int *)((int)((u8 *)arg0) + 0x2b860);
        *piVar8 = *piVar8 + 1;
        CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar3 * 0x380,owner->field_2504,0x6000
                      ,0x380);
      }
      else {
        if (arg3 == 0) {
          iStack_b8 = 0x19;
        }
        else {
          iStack_b8 = 0x21;
        }
        iVar3 = *(int *)((int)((u8 *)arg0) + 0x2b860);
        *piVar8 = *piVar8 + 1;
        CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar3 * 0x380,owner->field_2504,
                      iStack_b8 << 10,0x380);
        iVar3 = *(int *)((int)((u8 *)arg0) + 0x2b860);
        *piVar8 = *piVar8 + 1;
        CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar3 * 0x380,owner->field_2504,
                      (iStack_b8 + 1) * 0x400,0x380);
      }
      if (arg3 != 0) {
        *(byte *)(iVar1 + 0x20) = *(byte *)(iVar1 + 0x20) & 0x7f;
        *(short *)(iVar1 + 0x16) = (short)iStack_b0;
        iVar1 = iVar1 + 0x170;
      }
      iStack_b0 = (iStack_b0 + 0x18) * 0x10000 >> 0x10;
      DrawRuleParameterText(arg0,1,auStack_a4 + iVar9,(int *)auStack_9c,8,(iVar5 + 1) * 8 + 3,'\0',
                          (int *)0x0,(int *)0x0);
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 < 6);
  if (((arg3 != 0) && (iVar4 = CountPackedEntries((int)auStack_a4), iVar4 < 6)) &&
     (iVar4 = IsEditorModeAvailable(arg0), iVar4 == 0)) {
    iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860);
    *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar4 + 1;
    CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xa000,
                  0x380);
    iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860);
    *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar4 + 1;
    CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xc400,
                  0x380);
    iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860);
    *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar4 + 1;
    CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xc800,
                  0x380);
    iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860);
    *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar4 + 1;
    CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xa000,
                  0x380);
    *(byte *)(iVar1 + 0x20) = *(byte *)(iVar1 + 0x20) & 0x7f;
    *(short *)(iVar1 + 0x16) = (short)iStack_b0;
  }
  while (iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860),
        iVar4 < owner->field_2b864 + owner->field_2b868 + -2) {
    CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xa000,
                  0x380);
    *(int *)((int)((u8 *)arg0) + 0x2b860) = *(int *)((int)((u8 *)arg0) + 0x2b860) + 1;
  }
  *(int *)((int)((u8 *)arg0) + 0x2b860) = *(int *)((int)((u8 *)arg0) + 0x2b860) + 1;
  CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0xb000,0x380
               );
  iVar4 = *(int *)((int)((u8 *)arg0) + 0x2b860);
  *(int *)((int)((u8 *)arg0) + 0x2b860) = iVar4 + 1;
  CopyClampedBufferRange((void *)((int)((u8 *)arg0) + 0x2578),iVar4 * 0x380,owner->field_2504,0,0x380);
  FreeTextStringBuffer((int)auStack_74);
  return;
}

