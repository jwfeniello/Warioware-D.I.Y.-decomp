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
extern "C" s32 target_0200aa84(...);
extern "C" s32 target_0200c4e8(...);
extern "C" s32 target_0203099c(...);
extern "C" s32 target_02030f50(...);
extern "C" s32 target_02031408(...);
extern "C" s32 target_02031458(...);
extern "C" s32 target_02033198(...);
extern "C" u8 target_021cb850[];
extern "C" void target_01ff8398(...);
extern "C" void target_01ff842c(...);
extern "C" void target_01ff87cc(...);
extern "C" void target_0200ea20(...);
extern "C" void target_0200f144(...);
extern "C" void target_021e93b8(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[55560];
    s16 field_d908;
    u8 reserved_d90a[570];
    u8 field_db44;
    u8 reserved_db45[367];
    u8 field_dcb4;
    u8 reserved_dcb5[2899];
    Object_0200ea20 member_e808;
    u8 reserved_e809[31];
    u8 field_e828;
    u8 reserved_e829[3];
    s32 field_e82c;
    u8 reserved_e830[4];
    u8 field_e834;
    u8 reserved_e835[23];
    s32 field_e84c;
    s32 field_e850;
    u8 reserved_e854[884];
    u32 field_ebc8;
    s32 field_ebcc;
    u32 field_ebd0;
    s8 field_ebd4;
    u8 reserved_ebd5[11];
    u32 field_ebe0;
};
extern "C" void ov019_021eaed4_usa_field_method_members_raw(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  uint arg4;
  int iVar2;
  uint arg1;
  int aiStack_20 [2];
  
  if (owner->field_d908 == 0) {
    arg1 = owner->field_ebc8;
    iVar1 = target_02031408((*(s32 *)target_021cb850),arg1);
    if (iVar1 == 1) {
      iVar1 = target_02030f50((*(s32 *)target_021cb850),arg1);
      iVar1 = target_02031458((*(s32 *)target_021cb850),arg1,iVar1);
      if (iVar1 == 1) {
        return;
      }
    }
    if ((owner->field_e828 & 0xf) >> 3 == 0) {
      if (owner->field_ebd4 == '\0') {
        owner->field_ebe0 = 0;
        *(undefined1 *)((int)((u8 *)arg0) + 0xebd4) = 1;
      }
      iVar1 = target_02033198((void *)((int)((u8 *)arg0) + 0xeae8));
      if (iVar1 != 0) {
        owner->member_e808.method_0200ea20((s32)(1));
        owner->field_e834 = owner->field_e834 & 0xfe;
        target_01ff8398((void *)((int)((u8 *)arg0) + 0x2898),0);
        iVar1 = target_0200aa84((void *)((int)((u8 *)arg0) + 0xe8d0));
        target_01ff87cc((void *)((int)((u8 *)arg0) + 0x2898),0x28,iVar1 << 7);
        owner->field_db44 = owner->field_db44 & 0xfe;
        owner->field_dcb4 = owner->field_dcb4 & 0xfe;
      }
    }
    else {
      aiStack_20[0] =
           (int)(owner->field_e82c +
                ((uint)(owner->field_e82c >> 0xb) >> 0x14)) >> 0xc;
      target_021e93b8(aiStack_20,0,0x14);
      arg4 = target_0200c4e8(aiStack_20[0],0,0x10,0,0x20);
      target_01ff8398((void *)((int)((u8 *)arg0) + 0x2898),0);
      target_01ff842c((void *)((int)((u8 *)arg0) + 0x2898),0,0,0x20,arg4,1);
      iVar1 = target_0200aa84((void *)((int)((u8 *)arg0) + 0xe8d0));
      target_01ff87cc((void *)((int)((u8 *)arg0) + 0x2898),0x28,iVar1 << 7);
      if ((int)((uint)*(ushort *)
                       (owner->field_e84c + (owner->field_e850 + -1) * 0xc) *
               0x1000) <= owner->field_e82c) {
        do {
          iVar2 = owner->field_ebcc + 1;
          iVar1 = iVar2 >> 0x1f;
          *(uint *)((int)((u8 *)arg0) + 0xebcc) =
               ((uint)(iVar2 * 0x40000000 + iVar1) >> 0x1e | iVar1 << 2) - iVar1;
          owner->field_ebd0 = 0;
          owner->field_ebe0 = 0;
          *(undefined1 *)((int)((u8 *)arg0) + 0xebd4) = 0;
          iVar1 = target_0203099c((*(s32 *)target_021cb850),arg1,owner->field_ebcc);
        } while (iVar1 == 0);
        target_0200f144((void *)((int)((u8 *)arg0) + 0xe698),
                      (void *)((int)((u8 *)arg0) + (owner->field_ebcc + 5) * 0x170 + 0xd9a8),10,4
                     );
        owner->field_e834 = owner->field_e834 & 0xfe | 1;
      }
      if (owner->field_e82c < 1) {
        owner->member_e808.method_0200ea20((s32)(0));
        owner->field_ebe0 = 0;
        *(undefined1 *)((int)((u8 *)arg0) + 0xebd4) = 1;
      }
    }
  }
  return;
}

