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
extern "C" s32 target_02030ad8(...);
extern "C" s32 target_022063dc(...);
extern "C" s32 target_02206698(...);
extern "C" u8 target_021cb850[];
extern "C" void target_0200ea20(...);
extern "C" void target_0200ee2c(...);
extern "C" void target_0200ef78(...);
extern "C" void target_02011960(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[86360];
    Object_0200ea20 member_15158;
    u8 reserved_15159[91667];
    s32 field_2b76c;
};
extern "C" void ov019_021fccf0_usa_field_method_members_raw(undefined *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  bool bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint arg1;
  
  arg0[0x2dd4] = arg0[0x2dd4] & 0xfe | 1;
  iVar6 = (*(s32 *)target_021cb850);
  iVar4 = target_02030ad8((*(s32 *)target_021cb850),owner->field_2b76c);
  arg1 = (uint)(iVar4 != 0);
  target_0200ee2c(arg0 + 0x2f18,arg1);
  if ((arg1 == 0) || (iVar5 = target_02206698(arg0), iVar5 != 0)) {
    iVar5 = 0;
  }
  else {
    iVar5 = 1;
  }
  target_0200ee2c(arg0 + 0x3368,iVar5);
  target_0200ee2c(arg0 + 0x34d8,0);
  if ((iVar4 != 0) || (iVar4 = target_02206698(arg0), iVar4 != 0)) {
    iVar4 = 0;
  }
  else {
    iVar4 = 1;
  }
  target_0200ee2c(arg0 + 0x3648,iVar4);
  target_0200ee2c(arg0 + 0x37b8,0);
  if ((arg1 == 0) || (iVar4 = target_02206698(arg0), iVar4 != 0)) {
    iVar4 = 0;
  }
  else {
    iVar4 = 1;
  }
  target_0200ee2c(arg0 + 0x4618,iVar4);
  bVar1 = false;
  if ((0 < owner->field_2b76c) &&
     ((iVar4 = target_02030ad8(iVar6,owner->field_2b76c), iVar4 != 0 ||
      (iVar4 = target_02030ad8(iVar6,owner->field_2b76c + -1), iVar4 != 0)))) {
    bVar1 = true;
  }
  bVar2 = false;
  if ((owner->field_2b76c < 5) &&
     ((iVar4 = target_02030ad8(iVar6,owner->field_2b76c), iVar4 != 0 ||
      (iVar4 = target_02030ad8(iVar6,owner->field_2b76c + 1), iVar4 != 0)))) {
    bVar2 = true;
  }
  bVar3 = false;
  if (((owner->field_2b76c < 5) &&
      (iVar4 = target_02030ad8(iVar6,owner->field_2b76c), iVar4 != 0)) &&
     (iVar6 = target_02030ad8(iVar6,owner->field_2b76c + 1), iVar6 == 0)) {
    bVar3 = true;
  }
  iVar6 = target_022063dc(arg0);
  if ((iVar6 == 0) && (bVar1)) {
    iVar6 = 1;
  }
  else {
    iVar6 = 0;
  }
  target_0200ee2c(arg0 + 0x4788,iVar6);
  iVar6 = target_022063dc(arg0);
  if ((iVar6 == 0) && (bVar2)) {
    iVar6 = 1;
  }
  else {
    iVar6 = 0;
  }
  target_0200ee2c(arg0 + 0x48f8,iVar6);
  iVar6 = target_022063dc(arg0);
  if ((iVar6 == 0) && (bVar3)) {
    iVar6 = 1;
  }
  else {
    iVar6 = 0;
  }
  target_0200ee2c(arg0 + 0x4a68,iVar6);
  target_02011960(arg0 + 0x4618,0,0);
  iVar6 = target_02206698(arg0);
  if (iVar6 != 0) {
    target_0200ee2c(arg0 + 0x2f18,0);
    iVar6 = target_02030ad8((*(s32 *)target_021cb850),owner->field_2b76c);
    if (iVar6 == 0) {
      owner->member_15158.method_0200ea20((s32)(0));
      for (iVar6 = 0; iVar6 < 6; iVar6 = iVar6 + 1) {
        iVar4 = target_02030ad8((*(s32 *)target_021cb850),iVar6);
        if (iVar4 != 0) {
          owner->field_2b76c = iVar6;
          target_0200ee2c(arg0 + 0x34d8,1);
          owner->member_15158.method_0200ea20((s32)(1));
          target_0200ef78(arg0 + 0x15158,arg0 + owner->field_2b76c * 0x170 + 0x148b8);
          target_0200ee2c(arg0 + 0x2f18,1);
          break;
        }
      }
    }
    else {
      target_0200ee2c(arg0 + 0x34d8,1);
      target_0200ee2c(arg0 + 0x2f18,1);
    }
  }
  target_02011960(arg0 + 0x15158,0,0);
  return;
}

