/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
extern "C" u16 * target_020059b4(...);
extern "C" u8 target_020c97d8[];
extern "C" u8 target_021e5f04[];
extern "C" void target_0200ea20(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[36832];
    u16 field_8fe0;
    u16 field_8fe2;
    u8 reserved_8fe4[364];
    u16 field_9150;
    u16 field_9152;
    u8 reserved_9154[366];
    s16 field_92c2;
    u8 reserved_92c4[344];
    Object_0200ea20 member_941c;
    u8 reserved_941d[21];
    s16 field_9432;
    u8 reserved_9434[32592];
    s32 field_11384;
    u8 reserved_11388[1444];
    u32 field_1192c;
    s32 field_11930;
    u32 field_11934;
    s32 field_11938;
    u32 field_1193c;
    u8 reserved_11940[28];
    s32 field_1195c;
    u32 field_11960;
    u8 reserved_11964[1520];
    s32 field_11f54;
    s32 field_11f58;
    u8 reserved_11f5c[16];
    s32 field_11f6c;
    s32 field_11f70;
    u8 reserved_11f74[28872];
    s32 field_1903c;
    s32 field_19040;
    u32 field_19044;
};
extern "C" void ov007_021e10e8_usa_field_method_members_raw(undefined *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort *puVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  puVar4 = (ushort *)target_020059b4((undefined *)((u32)target_020c97d8));
  uVar1 = *puVar4;
  puVar5 = (unsigned char *)(target_020059b4((undefined *)((u32)target_020c97d8)));
  uVar8 = (uint)*(ushort *)(puVar5 + 2);
  iVar9 = owner->field_11f6c + ((uint)uVar1 - owner->field_11f54);
  iVar10 = owner->field_11f70 + (uVar8 - owner->field_11f58);
  uVar2 = (undefined2)((uint)(iVar9 * 0x10000) >> 0x10);
  owner->field_8fe0 = uVar2;
  uVar3 = (undefined2)((uint)(iVar10 * 0x10000) >> 0x10);
  owner->field_8fe2 = uVar3;
  owner->field_9150 = uVar2;
  owner->field_9152 = uVar3;
  owner->field_92c2 =
       ((short)(owner->field_1195c << 4) + 0x5a) - (short)owner->field_1192c;
  owner->field_11960 = 0xffffffff;
  iVar11 = *(int *)(arg0 + 0x1192c);
  iVar7 = 0;
  iVar6 = iVar11 >> 0x1f;
  iVar6 = ((uint)(iVar11 * 0x10000000 + iVar6) >> 0x1c | iVar6 << 4) - iVar6;
  while( true ) {
    if ((5 < iVar7) ||
       (iVar12 = iVar7 + ((int)(iVar11 + ((uint)(iVar11 >> 3) >> 0x1c)) >> 4),
       owner->field_11384 < iVar12)) goto code_r0x021e1218;
    iVar13 = *(short *)(iVar7 * 0x40 + 0x21e6384) - iVar6;
    if ((iVar10 < iVar13) && (iVar13 + -0x11 < iVar10)) break;
    iVar7 = iVar7 + 1;
  }
  owner->field_9432 = (*(short *)((iVar7 + 0x12) * 0x40 + ((u32)target_021e5f04)) - (short)iVar6) + -8;
  if (iVar7 == 5) {
    owner->field_9432 = owner->field_9432 + -1;
  }
  *(int *)(arg0 + 0x11960) = iVar12;
code_r0x021e1218:
  if (*(int *)(arg0 + 0x11960) == -1) {
    owner->member_941c.method_0200ea20((s32)(0));
  }
  else {
    owner->member_941c.method_0200ea20((s32)(1));
  }
  if ((owner->field_11930 == *(int *)(arg0 + 0x1192c)) && (5 < owner->field_11384)) {
    if (uVar8 < 0x50) {
      iVar6 = owner->field_11930 + -0x10;
      owner->field_11930 = iVar6;
      if (iVar6 < 0) {
        *(undefined4 *)(arg0 + 0x11930) = 0;
      }
      owner->field_1193c = 8;
      owner->field_11934 = owner->field_1192c;
    }
    if (0xa0 < uVar8) {
      iVar6 = owner->field_11930;
      owner->field_11930 = iVar6 + 0x10;
      if (owner->field_11938 < iVar6 + 0x10) {
        owner->field_11930 = owner->field_11938;
      }
      owner->field_1193c = 8;
      owner->field_11934 = owner->field_1192c;
    }
  }
  owner->field_19044 = owner->field_1192c;
  owner->field_1903c = iVar9;
  owner->field_19040 = iVar10;
  return;
}

