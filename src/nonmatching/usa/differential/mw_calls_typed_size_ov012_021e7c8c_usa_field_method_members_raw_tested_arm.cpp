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
extern "C" s32 target_02030914(...);
extern "C" s32 target_02030964(...);
extern "C" s32 target_020309f4(...);
extern "C" s32 target_02030a34(...);
extern "C" s32 target_02030a98(...);
extern "C" s32 target_0203137c(...);
extern "C" s32 target_021e9de8(...);
extern "C" s32 target_021e9e10(...);
extern "C" s32 target_021e9e64(...);
extern "C" s32 target_021e9ebc(...);
extern "C" s32 target_021e9f10(...);
extern "C" s32 target_021e9f64(...);
extern "C" s32 target_021e9fb8(...);
extern "C" s32 target_021e9ffc(...);
extern "C" u16 target_02031188(...);
extern "C" u16 target_0203135c(...);
extern "C" u8 target_021a2bd4[];
extern "C" u8 target_021a2c24[];
extern "C" u8 target_021a2ca4[];
extern "C" u8 target_021a2ca8[];
extern "C" u8 target_021cb850[];
extern "C" void * target_020315e4(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02011960(...);
extern "C" void target_021e9768(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[10602];
    u16 field_296a;
    u8 reserved_296c[3192];
    Object_0200ea20 member_35e4;
    u8 reserved_35e5[583];
    Object_0200ea20 member_382c;
    u8 reserved_382d[367];
    Object_0200ea20 member_399c;
    u8 reserved_399d[215];
    Object_0200ea20 member_3a74;
    u8 reserved_3a75[367];
    Object_0200ea20 member_3be4;
    u8 reserved_3be5[367];
    Object_0200ea20 member_3d54;
    u8 reserved_3d55[583];
    Object_0200ea20 member_3f9c;
    u8 reserved_3f9d[367];
    Object_0200ea20 member_410c;
    u8 reserved_410d[367];
    Object_0200ea20 member_427c;
    u8 reserved_427d[367];
    Object_0200ea20 member_43ec;
    u8 reserved_43ed[951];
    Object_0200ea20 member_47a4;
    u8 reserved_47a5[7207];
    Object_0200ea20 member_63cc;
};
extern "C" void ov012_021e7c8c_usa_field_method_members_raw(undefined *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  undefined *arg0_00;
  ushort uVar1;
  ushort uVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  
  owner->member_382c.method_0200ea20((s32)(1));
  owner->member_3a74.method_0200ea20((s32)(1));
  owner->member_3be4.method_0200ea20((s32)(1));
  if ((*(s32 *)target_021a2c24) == 1) {
    iVar4 = 2;
  }
  else {
    iVar4 = 0;
  }
  target_02011960(arg0 + 0x3a74,0,iVar4);
  if ((*(s32 *)target_021a2c24) == 1) {
    iVar4 = 2;
  }
  else {
    iVar4 = 0;
  }
  target_02011960(arg0 + 0x3e2c,0,iVar4);
  switch(owner->field_296a) {
  case 0:
    if ((*(s32 *)target_021a2ca8) == 0) {
      iVar4 = target_02030914((*(u32 * *)target_021cb850));
      if ((iVar4 == 0) && (iVar4 = target_021e9e10(), iVar4 == 0)) {
        iVar4 = 1;
      }
      else {
        iVar4 = 0;
      }
      owner->member_35e4.method_0200ea20((s32)(iVar4));
      owner->member_399c.method_0200ea20((s32)((uint)(iVar4 == 0)));
      owner->member_3d54.method_0200ea20((s32)(0));
      target_02011960(arg0 + 0x36bc,0,0);
      target_02011960(arg0 + 0x382c,0,0);
      iVar4 = target_021e9e10();
      if (iVar4 != 0) {
        target_02011960(arg0 + 0x3a74,0,2);
        owner->member_3be4.method_0200ea20((s32)(0));
      }
    }
    else {
      iVar5 = 0;
      iVar4 = target_02030964((int)(*(u32 * *)target_021cb850),(*(s32 *)target_021a2ca8) + -1);
      if ((iVar4 == 0) && (iVar4 = target_021e9e64(arg0,(*(s32 *)target_021a2ca8) + -1), iVar4 == 0)) {
        iVar5 = 1;
      }
      owner->member_35e4.method_0200ea20((s32)(iVar5));
      owner->member_399c.method_0200ea20((s32)(0));
      owner->member_3d54.method_0200ea20((s32)((uint)(iVar5 == 0)));
      owner->member_410c.method_0200ea20((s32)(1));
      iVar5 = target_0203137c((int)(*(u32 * *)target_021cb850));
      iVar4 = 0;
      if (iVar5 != 0xf) {
        iVar4 = target_021e9de8();
        if (iVar4 == 0) {
          iVar4 = 1;
        }
        else {
          iVar4 = 0;
        }
      }
      owner->member_3f9c.method_0200ea20((s32)(iVar4));
      owner->member_427c.method_0200ea20((s32)(1));
      uVar1 = target_0203135c((int)(*(u32 * *)target_021cb850));
      if (uVar1 == 0) {
        iVar4 = 2;
      }
      else {
        iVar4 = 0;
      }
      target_02011960(arg0 + 0x36bc,0,iVar4);
      uVar1 = target_0203135c((int)(*(u32 * *)target_021cb850));
      if (uVar1 == 0) {
        iVar4 = 2;
      }
      else {
        iVar4 = 0;
      }
      target_02011960(arg0 + 0x382c,0,iVar4);
      iVar4 = target_02030a34((*(u32 * *)target_021cb850),(*(s32 *)target_021a2ca8) + -1,0);
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = 2;
      }
      target_02011960(arg0 + 0x410c,0,iVar4);
      arg0_00 = (unsigned char *)((*(u32 * *)target_021cb850));
      uVar1 = target_02031188((*(u32 * *)target_021cb850),(*(s32 *)target_021a2ca8) + -1);
      uVar2 = target_0203135c((int)arg0_00);
      if (uVar2 < uVar1) {
        iVar4 = 2;
      }
      else {
        iVar4 = 0;
      }
      target_02011960(arg0 + 0x3f9c,0,iVar4);
      iVar4 = target_021e9e64(arg0,(*(s32 *)target_021a2ca8) + -1);
      if (iVar4 != 0) {
        target_02011960(arg0 + 0x3e2c,0,2);
        owner->member_3f9c.method_0200ea20((s32)(0));
        owner->member_410c.method_0200ea20((s32)(0));
        owner->member_427c.method_0200ea20((s32)(0));
      }
    }
    break;
  case 1:
    iVar4 = target_020309f4((int)(*(u32 * *)target_021cb850),0);
    if ((iVar4 == 0) && (iVar4 = target_021e9ebc(arg0), iVar4 == 0)) {
      iVar4 = 1;
    }
    else {
      iVar4 = 0;
    }
    owner->member_35e4.method_0200ea20((s32)(iVar4));
    owner->member_399c.method_0200ea20((s32)((uint)(iVar4 == 0)));
    owner->member_3d54.method_0200ea20((s32)(0));
    target_02011960(arg0 + 0x36bc,0,0);
    target_02011960(arg0 + 0x382c,0,0);
    iVar4 = target_021e9ebc(arg0);
    if (iVar4 != 0) {
      target_02011960(arg0 + 0x3a74,0,2);
      owner->member_3be4.method_0200ea20((s32)(0));
    }
    break;
  case 2:
    if ((*(s32 *)target_021a2ca4) == 0) {
      iVar4 = target_02030a98((int)(*(u32 * *)target_021cb850));
      owner->member_35e4.method_0200ea20((s32)((uint)(iVar4 == 0)));
      owner->member_399c.method_0200ea20((s32)((uint)((iVar4 == 0) == 0)));
      owner->member_3d54.method_0200ea20((s32)(0));
      if (((*(s32 *)target_021a2ca4) == 0) && (iVar4 = target_0203137c((int)(*(u32 * *)target_021cb850)), iVar4 == 0)) {
        iVar4 = 2;
      }
      else {
        iVar4 = 0;
      }
      target_02011960(arg0 + 0x36bc,0,iVar4);
      owner->member_382c.method_0200ea20((s32)(0));
      iVar4 = target_021e9f10();
      if (iVar4 != 0) {
        target_02011960(arg0 + 0x3a74,0,2);
        owner->member_3be4.method_0200ea20((s32)(0));
        owner->member_35e4.method_0200ea20((s32)(0));
      }
    }
    else {
      pcVar3 = (char *)(target_020315e4((*(u32 * *)target_021cb850)));
      if ((*pcVar3 == '\0') && (iVar4 = target_021e9f64(), iVar4 == 0)) {
        iVar4 = 1;
      }
      else {
        iVar4 = 0;
      }
      owner->member_35e4.method_0200ea20((s32)(iVar4));
      owner->member_399c.method_0200ea20((s32)((uint)(iVar4 == 0)));
      owner->member_3d54.method_0200ea20((s32)(0));
      target_02011960(arg0 + 0x36bc,0,0);
      owner->member_382c.method_0200ea20((s32)(0));
      iVar4 = target_021e9f64();
      if (iVar4 != 0) {
        owner->member_3a74.method_0200ea20((s32)(0));
        owner->member_3be4.method_0200ea20((s32)(0));
      }
    }
    break;
  case 3:
    if ((*(s32 *)target_021a2bd4) == 0) {
      owner->member_35e4.method_0200ea20((s32)(0));
      iVar4 = target_021e9fb8();
      owner->member_399c.method_0200ea20((s32)((uint)(iVar4 == 0)));
      owner->member_3d54.method_0200ea20((s32)(0));
      owner->member_3be4.method_0200ea20((s32)(0));
    }
    else {
      owner->member_35e4.method_0200ea20((s32)(0));
      iVar4 = target_021e9ffc();
      owner->member_399c.method_0200ea20((s32)((uint)(iVar4 == 0)));
      owner->member_3d54.method_0200ea20((s32)(0));
      owner->member_3be4.method_0200ea20((s32)(0));
    }
  }
  owner->member_43ec.method_0200ea20((s32)(0));
  owner->member_47a4.method_0200ea20((s32)(0));
  owner->member_63cc.method_0200ea20((s32)(0));
  target_021e9768(arg0);
  return;
}

